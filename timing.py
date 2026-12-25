from pathlib import Path
cues={};lrc=[]; lines=[]
def put(t,st,words):
    t=round(t,3)
    assert t not in cues
    cues[t]=(st,words)
put(0,0,'-')
put(11.72,0,'-')
put(18.91,6,'1')
put(19.335,6,'2')
put(19.765,6,'3')
put(20.19,0,'-')
put(23.62,10,'1 2 3')
put(25.33,10,'THE LONGEST|DREAM')
put(27.05,0,'-')
put(88.73,0,'-')
put(97.12,0,'-')
put(149.48,0,'-')
put(199.77,10,'1 2 3')
put(201.48,10,'THE LONGEST|DREAM')
put(205.76,0,'-')
put(214,0,'-')
# Second attacks within the original line. Word order is checked below.
cuts={
    '00:33.73':(35.02,1,'(Yuh!) I knew|some day,',"I'd be stabbed|in the back"),
    '00:35.73':(36.82,2,"But I couldn't|imagine","that it'd be|you"),
    '00:39.27':(40.42,0,"And I didn't dig|one grave,","you see, I dug|two"),
    '00:44.30':(45.23,9,"I grip|on you","like I grip my|Blåhaj"),
    '00:46.27':(47.08,1,"Your face|turns blue","and I think of|new times"),
    '00:47.94':(48.73,4,"Pushed me to|the edge,","now we both|off the cliff"),
    '00:49.56':(50.30,2,"Maybe we|fly","or end up|in abyss"),
    '00:53.02':(53.75,8,"The world is a","fucked up place|sometimes"),
    '00:54.90':(55.66,5,"There's 13|reasons","why we should|be done"),
    '00:56.34':(57.34,1,"Now let's create|problems,","one hundred|and one"),
    '01:43.17':(104.06,8,"I got|punch drunk","off your|spit"),
    '01:49.72':(110.51,4,"My hide is|your shield","just to hide|from the weather"),
    '01:51.37':(112.24,5,"We came in|as one,","now we dying|together"),
    '01:53.09':(113.83,9,"Denying my|feathers,","I'm peacocking,|boo"),
    '01:54.50':(115.65,1,"Left a crack|in my head,","now, I'm coming|to roost"),
    '01:56.75':(117.40,1,'On three,',"let's jump|off the roof (What?)"),
    '01:58.41':(119.10,8,'On three,',"let's jump|off the roof (What?)"),
    '02:00.28':(120.93,0,'On three,',"let's jump|off the roof (What?)")
}

for line in Path('score.txt').read_text().splitlines():
    clock,st,txt=line.split(' ',2);st=int(st)
    t=int(clock[:2])*60+float(clock[3:])
    txt0=txt.replace('|',' ') if txt!='-' else ''
    lrc.append('['+clock+'] '+txt0)
    lines.append([t,txt0])
    a,_,b=txt.partition('|')
    if clock in cuts:
        k,n,first,second=cuts[clock]
        put(t,st,first);put(k,n,second)
    elif txt.startswith('We wanted this,'):
        k,n={63.92:(65.66,5),70.85:(72.58,8),77.70:(79.42,9),84.59:(86.32,8),125.68:(127.39,4),132.50:(134.25,1),139.4:(141.12,8),146.23:(147.93,7),153.25:(154.87,2),159.87:(161.67,7),166.76:(168.56,0),173.68:(175.38,8)}[round(t,2)]
        put(t,st,a.replace(' this','|this'));put(k,n,b.replace(' this','|this'))
    elif 'and count' in txt:
        j,k={67.43:(69.02,69.59),129.24:(130.76,131.31),156.42:(158.08,158.66)}[round(t,2)]
        put(t,st,a.replace(' the edge','|the edge').replace(' so close','|so close'));put(j,3,'and count')
        for u,w in enumerate(b.split()[2:]):put(k+u*.42857,6,w)
    elif txt.startswith('One, two, three, jump'):
        for u,w in enumerate(txt.split()):put(t+u*.42857,6 if u<3 else 8,w)
    elif txt.startswith('Pain,'):
        for u,w in enumerate(a.split()):put(t+u*.43,[3,1,8][u],w)
        put(59.56,1,b.replace(' the ',' the|'))
    elif txt.startswith('Hold onto'):
        put(t,st,a)
        mid,end={60.87:(61.84,62.68),122.38:(123.70,124.54),150.85:(151.61,152.32)}[round(t,2)]
        put(mid,7 if st==7 else 1,'torn-up');put(end,7 if st==7 else 2,'sweater|sleeves')
    elif txt.startswith('We lived'):
        put(t,st,'We lived in|a cage,');put(t+1.68,2,'but we die|so free')
    elif txt.startswith(('Now I','Now come')):
        put(t,st,a.replace(' waking','|waking').replace(' wake','|wake'))
        put(t+1.68,2,'from the|longest dream')
    else:put(t,st,txt)
keys=sorted(cues)
norm=lambda x:' '.join(x.lower().replace('|',' ').split())
for i,(t,words) in enumerate(lines[:-1]):
    got=norm(' '.join(cues[k][1] for k in keys if round(t,2)<=k<round(lines[i+1][0],2) and cues[k][1]!='-' and not 18<=k<28))
    assert got==norm(words),(t,got,words)
print(len(keys),len(lines)-1,'checked')
Path('123.lrc').write_text('\n'.join(lrc)+'\n')
Path('lyrics.txt').write_text(''.join(f'{k:.3f} {cues[k][0]} {cues[k][1]}\n' for k in keys))
