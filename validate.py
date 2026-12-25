from pathlib import Path
for file in ['lyrics.txt','camera.txt']:
    rows=Path(file).read_text().splitlines()
    times=[]
    for i,row in enumerate(rows,1):
        if file=='lyrics.txt':
            t,style,words=row.split(' ',2)
            assert int(style) in range(11) and all(32<=ord(c)<127 or c in 'Åå' for c in words) and words.count('|')<=1,(file,i)
        else:
            t,env,obj,pal,x,y,z1,z2,dx,dy=row.split()
            assert int(env) in range(11) and int(obj) in range(9) and int(pal) in range(7),(file,i)
            assert 0<float(z1)<=3 and 0<float(z2)<=3,(file,i)
            list(map(float,[x,y,dx,dy]))
        assert not times or times[-1]<float(t),(file,i)
        times.append(float(t))
    assert times[0]==0 and times[-1]==214,file
    Path(file).write_bytes(('\n'.join(rows)+'\n').encode('utf8'))
