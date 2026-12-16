"""Generate C++ bitmap glyph tables locally. Requires Pillow. No TTF is bundled."""
import argparse, pathlib, unicodedata
from PIL import Image, ImageDraw, ImageFont
p=argparse.ArgumentParser();p.add_argument('regular');p.add_argument('bold');p.add_argument('--out',default=str(pathlib.Path(__file__).resolve().parents[1]/'UiGlyphs.h'));a=p.parse_args()
chars=set(range(32,127))|set(range(0x1ea0,0x1efa))|{0x110,0x111,0x102,0x103,0x128,0x129,0x168,0x169,0x1a0,0x1a1,0x1af,0x1b0,0xb0,0x2013,0x2014,0x2212}|set(range(0xc0,0x100)); chars=sorted(chars)
out=['#pragma once','#include <stdint.h>','namespace fontui {','struct Glyph { uint16_t cp; uint32_t offset; uint8_t w,h,advance; int8_t left,top; };','struct Font { const Glyph* glyphs; const uint8_t* bits; uint16_t count; uint8_t height; };']
for name,path,size in [('small',a.regular,12),('medium',a.bold,16),('large',a.bold,20)]:
 f=ImageFont.truetype(path,size); asc,desc=f.getmetrics(); data=[]; gs=[]
 for cp in chars:
  c=chr(cp); l,t,r,b=f.getbbox(c); w,h=max(0,r-l),max(0,b-t); adv=max(1,round(f.getlength(c)));off=len(data)
  if w and h:
   im=Image.new('L',(w,h));ImageDraw.Draw(im).text((-l,-t),c,font=f,fill=255)
   pix=list(im.get_flattened_data() if hasattr(im,"get_flattened_data") else im.getdata());data.extend(sum((1<<(7-k)) for k in range(8) if j+k<len(pix) and pix[j+k]>=90) for j in range(0,len(pix),8))
  gs.append(f'{{{cp},{off},{w},{h},{adv},{l},{t}}}')
 out.append(f'static const Glyph {name}Glyphs[]={{'+','.join(gs)+'};')
 out.append(f'static const uint8_t {name}Bits[]={{'+','.join(map(str,data))+'};')
 out.append(f'static const Font {name}={{{name}Glyphs,{name}Bits,{len(gs)},{asc+desc}}};')
out.append('}');pathlib.Path(a.out).write_text('\n'.join(out)+'\n',encoding='utf-8')
