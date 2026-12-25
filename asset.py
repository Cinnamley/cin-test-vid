from PIL import Image, ImageDraw, ImageFont
from scipy import ndimage as ndi
import numpy as np,glob,struct
with open('glyph','wb') as f:
 for fam,weight,stroke in [('bebas-neue','400Regular',5),('bodoni-moda','700Bold_Italic',1),('montserrat','700Bold',3),('caveat','700Bold',1)]:
  font=ImageFont.truetype(glob.glob('fonts/'+fam+'/*_'+weight+'.ttf')[0],360)
  for c in list(map(chr,range(32,127)))+["Å"]:
   x,y,r,b=font.getbbox(c,anchor='ls',stroke_width=stroke)
   W,H=r-x+44,b-y+44
   im=Image.new('L',(W,H))
   ImageDraw.Draw(im).text((22-x,22-y),c,font=font,anchor='ls',fill=255,stroke_width=stroke,stroke_fill=255)
   dat=np.asarray(im)
   dist=ndi.distance_transform_edt(dat<128).astype('f')
   dist[dat>=128]=-ndi.distance_transform_edt(dat>=128)[dat>=128]
   f.write(struct.pack('6i',W,H,x-22,y-22,int(font.getlength(c))+2*stroke,font.getbbox('H',anchor='ls')[3]-font.getbbox('H',anchor='ls')[1]))
   f.write(np.clip(128-dist*6.,0,255).astype('uint8').tobytes())
rng=np.random.default_rng(234)
n=2048
cloud=np.zeros((n,n))
for i in range(2,12):
 a=2**i
 cloud+=ndi.zoom(rng.normal(size=(a,a)),n/a,order=3,mode='grid-wrap',grid_mode=True)*.715**(i-2)
cloud=np.clip(127+cloud*38,0,255)
cloud.astype('uint8').tofile('sky')
