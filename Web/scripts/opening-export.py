"""Extract only transform keys from the existing onboarding sequence. Read-only."""
import os, unreal as u, json
seq=u.load_asset('/Game/OfficePrototype/LS_MeetingStaffBadge')
fps=seq.get_display_rate()
out={'fps':fps.numerator/fps.denominator,'tracks':{}}
for binding in seq.get_bindings():
    name=str(binding.get_display_name())
    tracks={}
    for track in binding.get_tracks():
        kind=str(track.get_class().get_name())
        if 'Transform' not in kind and 'Float' not in kind: continue
        keys=[]
        for section in track.get_sections():
            for channel in section.get_all_channels():
                if not hasattr(channel,'get_keys'):continue
                samples=[]
                for k in channel.get_keys():
                    t=k.get_time()
                    samples.append([t.frame_number.value+t.sub_frame,round(float(k.get_value()),5)])
                if samples: keys.append(samples)
        if keys: tracks[str(track.get_display_name())]=keys
    if tracks:out['tracks'][name]=tracks
u.log('Opening '+str([(n,list(t)) for n,t in out['tracks'].items()]))
with open(os.environ['INTERN_EXPORT'],'w',encoding='utf8') as f:json.dump(out,f,separators=(',',':'))
