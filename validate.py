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

cues = Path('lyrics.txt').read_text().splitlines()
expected = [(n,i,w) for n,line in enumerate(cues)
            for i,w in enumerate(line.split(' ',2)[2].replace('|',' ').split()) if w!='-']
words = [line.split() for line in Path('words.txt').read_text().splitlines()]
assert [(int(n),int(i),w) for n,i,t,w in words] == expected
last = -1
for n,i,t,w in words:
    j=int(n)
    assert float(cues[j].split()[0]) <= float(t) < float(cues[j+1].split()[0])
    assert float(t)>last
    last=float(t)
keys = [line.split() for line in Path('morph.txt').read_text().splitlines()]
last=-1
for t,shape,color,size,angle in keys:
    assert float(t)>last and int(shape) in range(7) and int(color) in range(7)
    assert 0<float(size)<2 and abs(float(angle))<10000
    last=float(t)
assert float(keys[0][0])==0 and last>=213.216
