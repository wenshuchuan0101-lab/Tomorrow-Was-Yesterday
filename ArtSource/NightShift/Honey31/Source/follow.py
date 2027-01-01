"""Bind clumps to a light local tetrahedral frame per root.
A native Geometry Nodes modifier samples the frame after deformation.
It transforms full three-dimensional strands, never a flat facing card.
"""
from action import *
def vector_graph(k,carrier):
    t=D.node_groups.new('Bristle   ·   '+k,'GeometryNodeTree')
    t.interface.new_socket(name='Geometry',in_out='INPUT',socket_type='NodeSocketGeometry')
    t.interface.new_socket(name='Geometry',in_out='OUTPUT',socket_type='NodeSocketGeometry')
    def mk(tp,x,y,label=None):
        ob=t.nodes.new(tp);ob.location=x,y
        if label:ob.label=label
        return ob
    wire=t.links.new
    inlet=mk('NodeGroupInput',-1120,551)
    outlet=mk('NodeGroupOutput',1070,480)
    trans=mk('GeometryNodeSetPosition',839,387,'Reorient each lock')
    wire(trans.outputs[0],outlet.inputs[0])
    wire(inlet.outputs[0],trans.inputs[0])
    obj=mk('GeometryNodeObjectInfo',-1060,-146,'Armature frames')
    obj.transform_space='ORIGINAL';obj.inputs[0].default_value=carrier
    at=mk('GeometryNodeInputNamedAttribute',-1060,250,'Anchor')
    at.data_type='INT';at.inputs[0].default_value='socket'
    pos=mk('GeometryNodeInputPosition',-1040,-471)
    def vector(x,y,op,p,q):
        n=mk('ShaderNodeVectorMath',x,y);n.operation=op
        wire(p,n.inputs[0]);wire(q,n.inputs[3 if op=='SCALE' else 1])
        return n.outputs[0]
    def point(idx,v,x,y):
        j=at.outputs[0]
        if idx:
            a=mk('FunctionNodeIntegerMath',x-185,y,'Vertex offset')
            a.operation='ADD'
            wire(j,a.inputs[0]);a.inputs[1].default_value=idx;j=a.outputs[0]
        n=mk('GeometryNodeSampleIndex',x,y);n.data_type='FLOAT_VECTOR';n.domain='POINT'
        wire(obj.outputs['Geometry'],n.inputs[0])
        wire(v,n.inputs['Value']);wire(j,n.inputs['Index'])
        return n.outputs[0]
    rest=mk('GeometryNodeInputNamedAttribute',-861,513,'Bind origin')
    rest.data_type='FLOAT_VECTOR';rest.inputs[0].default_value='RestOrigin'
    o=point(0,pos.outputs[0],-445,101)
    dif=vector(-465,465,'SUBTRACT',pos.outputs[0],rest.outputs[0])
    sep=mk('ShaderNodeSeparateXYZ',-234,429)
    wire(dif,sep.inputs[0])
    # Longest furnishings continue after the tail skeleton has reversed.
    # flex only the outer length. Roots remain pinned to their skin patch.
    flex=[]
    if k=='Tail':
        for j,(attribute,label) in enumerate([('BendY','Drift'),('BendZ','Rise')]):
            handle=mk('ShaderNodeValue',-1100,1160+151*j,label)
            handle.name=label
            attr=mk('GeometryNodeInputNamedAttribute',-1100,828+159*j,'Feather / '+attribute)
            attr.data_type='FLOAT_VECTOR';attr.inputs[0].default_value=attribute
            extra=vector(-792,812+152*j,'SCALE',attr.outputs[0],handle.outputs[0])
            dif=vector(-480+184*j,794,'ADD',dif,extra)
        wire(dif,sep.inputs[0])
    current=o
    for c in range(3):
        y=-181-277*c
        new=point(c+1,pos.outputs[0],-444,y)
        frame=vector(-210,y,'SUBTRACT',new,o)
        part=vector(14,y,'SCALE',frame,sep.outputs[c])
        current=vector(221+200*c,246,'ADD',current,part)
    wire(current,trans.inputs['Position'])
    return t

def comb_rig(arm,obj,k,p,roots):
    if k in ['Head','Jaw']:
        joint(arm,obj,k)
        return
    # One local frame per group of roots. Use the actual skin weights;
    # the oblique ear feathering and the curved tail move with the joints.
    ids,idx=np.unique(roots,return_inverse=True)
    anchors=p[ids];indices=np.asarray(idx.ravel(),dtype='i')
    weights=body_weights(k,anchors)
    vertices=anchors[:,None,:]+np.asarray([[0,0,0],[100,0,0],[0,100,0],[0,0,100]],dtype='f')[None,:,:]
    helper=geom('Socket   ·   '+k,vertices.reshape(-1,3),[],None,guides,None,False)
    helper.display_type='WIRE'
    skinned(arm,helper,{k1:np.repeat(w,4) for k1,w in weights.items()})
    helper.hide_render=True;helper.hide_set(True);helper.hide_select=True
    obj.parent=arm
    attrib(obj.data,'socket',indices*4,'INT','CURVE')
    attrib(obj.data,'RestOrigin',anchors[indices]*S,'FLOAT_VECTOR','CURVE')
    mod=obj.modifiers.new('Miel   ·   Follow the spine','NODES')
    mod.node_group=vector_graph(k,helper)
    if k=='Tail':
        co=obj.data.position_data
        xy=np.empty(len(co)*3,'f');co.foreach_get('vector',xy)
        xy=xy.reshape(-1,3)
        N=len(xy)//len(p)
        r=xy.reshape(-1,N,3)
        L=np.linalg.norm(r[:,-1]-r[:,0],axis=1)/S
        u=step(-38.,-67.,p[:,0])
        g=(np.linspace(0,1,N)**1.93)[None,:]*(.23+.77*u[:,None])*L[:,None]
        # up to 19% of local fibre length, at maximum speed only
        attrib(obj.data,'BendY',vec(0.,.19*(g*S).ravel(),0.),'FLOAT_VECTOR')
        attrib(obj.data,'BendZ',vec(.022*(g*S).ravel(),0.,.122*(g*S).ravel()),'FLOAT_VECTOR')
        for label in ('Drift','Rise'):
            key=mod.node_group.nodes[label].outputs[0]
            owner=arm.pose.bones['Tail.10'];owner[label]=0.
            owner.id_properties_ui(label).update(min=-1.,max=1.,default=0.,description='羽毛随动 / Secondary motion')
            f=key.driver_add('default_value');driver=f.driver;driver.type='AVERAGE'
            var=driver.variables.new();var.type='SINGLE_PROP';var.name='flow'
            var.targets[0].id=arm;var.targets[0].data_path='pose.bones["Tail.10"]["'+label+'"]'
    obj['Binding']='Native curves • skinned root frames • no Python callback.'
