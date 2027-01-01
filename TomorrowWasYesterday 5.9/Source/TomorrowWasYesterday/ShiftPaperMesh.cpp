#include "ShiftPaperMesh.h"
#include "ShiftStationery.h"
#include "DynamicMeshBuilder.h"
#include "LocalVertexFactory.h"
#include "Materials/Material.h"
#include "Materials/MaterialRenderProxy.h"
#include "PrimitiveDrawingUtils.h"
#include "PrimitiveSceneProxy.h"
#include "PrimitiveUniformShaderParametersBuilder.h"
#include "SceneInterface.h"
#include "SceneView.h"
#include "StaticMeshResources.h"
#include "Tasks/Task.h"

// Keep just the source for re-registration. No UObject, game state or GPU
// resource is accessed by a packing task. Each proxy owns its own buffers.
struct FShiftImprint
{
    TArray<FVector> Points,Normals;
    TArray<FVector2D> Page,Finish;
    TArray<FColor> Colours;
    TArray<int32> Indices;

    explicit FShiftImprint(OfficePress::Batch& B)
      : Points(MoveTemp(B.Vert)),Normals(MoveTemp(B.Norm)),Page(MoveTemp(B.Print)),
        Finish(MoveTemp(B.Surface)),Colours(MoveTemp(B.Tones)),Indices(MoveTemp(B.Tri)) {}
};

namespace
{
class FShiftPaperProxy final : public FPrimitiveSceneProxy
{
    FStaticMeshVertexBuffers Streams;
    FDynamicMeshIndexBuffer32 Triangles;
    FLocalVertexFactory Factory;
    const FMaterialRenderProxy* Pigment;
    FMaterialRelevance Relevance;
    UE::Tasks::FTask Prepare;
    uint32 VertexCount,TriangleCount;

    void Pack(const FShiftImprint& Source)
    {
        // These sheets use just two UV sets: printed matter and the local
        // material index / intensity. Match the packed normal on existing PMCs.
        const int32 Count=Source.Points.Num();
        Streams.PositionVertexBuffer.Init(Count);
        Streams.ColorVertexBuffer.Init(Count);
        auto& Surface=Streams.StaticMeshVertexBuffer;
        Surface.Init(Count,2);
        FDynamicMeshVertex Basis;
        Basis.TangentX=FVector3f(1,0,0);
        for(int32 I=0;I<Count;++I)
        {
            Streams.PositionVertexBuffer.VertexPosition(I)=FVector3f(Source.Points[I]);
            Streams.ColorVertexBuffer.VertexColor(I)=Source.Colours[I];
            Basis.TangentZ=Source.Normals[I];
            Basis.TangentZ.Vector.W=127;
            Surface.SetVertexTangents(I,FVector3f(1,0,0),Basis.GetTangentY(),Basis.TangentZ.ToFVector3f());
            Surface.SetVertexUV(I,0,FVector2f(Source.Page[I]));
            Surface.SetVertexUV(I,1,FVector2f(Source.Finish[I]));
        }
        Triangles.Indices.SetNumUninitialized(Source.Indices.Num());
        FMemory::Memcpy(Triangles.Indices.GetData(),Source.Indices.GetData(),sizeof(uint32)*Source.Indices.Num());
    }

public:
    FShiftPaperProxy(UShiftPaperMesh* Owner,TSharedRef<const FShiftImprint,ESPMode::ThreadSafe> Sheet)
      : FPrimitiveSceneProxy(Owner),Factory(GetScene().GetFeatureLevel(),"FShiftPaperProxy"),
        Pigment(Owner->GetMaterial(0)->GetRenderProxy()),Relevance(Owner->GetMaterialRelevance(GetScene().GetShaderPlatform())),
        VertexCount(Sheet->Points.Num()),TriangleCount(Sheet->Indices.Num()/3)
    {
        // The next batch is authored concurrently, with no extra frame of
        // latency. No partially built primitive enters the camera.
        Prepare=UE::Tasks::Launch(UE_SOURCE_LOCATION,[this,Sheet]{Pack(*Sheet);});
    }
    virtual void CreateRenderThreadResources(FRHICommandListBase& RHICmdList) override
    {
        Prepare.Wait();
        Streams.PositionVertexBuffer.InitResource(RHICmdList);
        Streams.StaticMeshVertexBuffer.InitResource(RHICmdList);
        Streams.ColorVertexBuffer.InitResource(RHICmdList);
        Triangles.InitResource(RHICmdList);
        FLocalVertexFactory::FDataType Layout;
        Streams.PositionVertexBuffer.BindPositionVertexBuffer(&Factory,Layout);
        Streams.StaticMeshVertexBuffer.BindTangentVertexBuffer(&Factory,Layout);
        Streams.StaticMeshVertexBuffer.BindPackedTexCoordVertexBuffer(&Factory,Layout);
        Streams.StaticMeshVertexBuffer.BindLightMapVertexBuffer(&Factory,Layout,0);
        Streams.ColorVertexBuffer.BindColorVertexBuffer(&Factory,Layout);
        Factory.SetData(RHICmdList,Layout);
        Factory.InitResource(RHICmdList);
    }
    virtual ~FShiftPaperProxy() override
    {
        // A component can be removed while a level is streaming in.
        Prepare.Wait();
        Factory.ReleaseResource();
        Triangles.ReleaseResource();
        Streams.ColorVertexBuffer.ReleaseResource();
        Streams.StaticMeshVertexBuffer.ReleaseResource();
        Streams.PositionVertexBuffer.ReleaseResource();
    }
    virtual SIZE_T GetTypeHash() const override
    {
        static int32 Identifier;
        return reinterpret_cast<SIZE_T>(&Identifier);
    }
    virtual uint32 GetMemoryFootprint() const override
    {
        return uint32(sizeof(*this)+FPrimitiveSceneProxy::GetAllocatedSize()+Triangles.Indices.GetAllocatedSize()+VertexCount*32);
    }
    virtual FPrimitiveViewRelevance GetViewRelevance(const FSceneView* View) const override
    {
        FPrimitiveViewRelevance Out;
        Out.bDrawRelevance=IsShown(View);
        Out.bDynamicRelevance=true;
        Out.bShadowRelevance=false;
        Out.bRenderInMainPass=ShouldRenderInMainPass();
        Out.bRenderCustomDepth=ShouldRenderCustomDepth();
        Relevance.SetPrimitiveViewRelevance(Out);
        Out.bVelocityRelevance=DrawsVelocity()&&Out.bOpaque&&Out.bRenderInMainPass;
        return Out;
    }
    virtual bool CanBeOccluded() const override {return !Relevance.bDisableDepthTest;}
    virtual void GetDynamicMeshElements(const TArray<const FSceneView*>& Views,const FSceneViewFamily& Family,
        uint32 Visible,FMeshElementCollector& Collector) const override
    {
        for(int32 I=0;I<Views.Num();++I)
        {
            if(!(Visible&(1u<<I)))continue;
            FMeshBatch& Mesh=Collector.AllocateMesh();
            Mesh.Type=PT_TriangleList;
            Mesh.VertexFactory=&Factory;
            Mesh.MaterialRenderProxy=Pigment;
            Mesh.ReverseCulling=IsLocalToWorldDeterminantNegative();
            Mesh.CastShadow=false;
            Mesh.DepthPriorityGroup=SDPG_World;
            Mesh.bCanApplyViewModeOverrides=false;
            Mesh.bWireframe=Family.EngineShowFlags.Wireframe;
            auto& Face=Mesh.Elements[0];
            Face.IndexBuffer=&Triangles;
            Face.FirstIndex=0;
            Face.MinVertexIndex=0;
            Face.MaxVertexIndex=VertexCount-1;
            Face.NumPrimitives=TriangleCount;
            auto& Parameters=Collector.AllocateOneFrameResource<FDynamicPrimitiveUniformBuffer>();
            FPrimitiveUniformShaderParametersBuilder Values;
            BuildUniformShaderParameters(Values);
            Parameters.Set(Collector.GetRHICommandList(),Values);
            Face.PrimitiveUniformBufferResource=&Parameters.UniformBuffer;
            Collector.AddMesh(I,Mesh);
        }
    }
};
}

UShiftPaperMesh::UShiftPaperMesh()
{
    SetCanEverAffectNavigation(false);
    SetCastShadow(false);
    SetCollisionEnabled(ECollisionEnabled::NoCollision);
    SetVisibleInRayTracing(false);
    SetGenerateOverlapEvents(false);
}
void UShiftPaperMesh::TakeSheet(OfficePress::Batch& Sheet)
{
    check(!IsRegistered()&&!Print);
    const FBox Box(Sheet.Vert);
    Local=FBoxSphereBounds(Box);
    Print=MakeShared<FShiftImprint,ESPMode::ThreadSafe>(Sheet);
}
FBoxSphereBounds UShiftPaperMesh::CalcBounds(const FTransform& Transform) const
{
    auto Result=Local.TransformBy(Transform);
    Result.BoxExtent*=BoundsScale;
    Result.SphereRadius*=BoundsScale;
    return Result;
}
FPrimitiveSceneProxy* UShiftPaperMesh::CreateSceneProxy()
{
    return Print&&GetMaterial(0)?new FShiftPaperProxy(this,Print.ToSharedRef()):nullptr;
}
