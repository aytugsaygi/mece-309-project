// Telefonda açılan kumanda sayfası
#pragma once
const char SAYFA[] PROGMEM = R"HTML(<!doctype html>
<html lang="tr"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover,user-scalable=no">
<title>MECE-309 Robot</title>
<style>
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent;-webkit-user-select:none;user-select:none}
html,body{margin:0;height:100%;background:#12161b;color:#e8edf2;font:16px -apple-system,system-ui,sans-serif;overscroll-behavior:none}
main{max-width:460px;margin:auto;padding:calc(12px + env(safe-area-inset-top)) 14px calc(16px + env(safe-area-inset-bottom));display:grid;gap:12px}
#durum{padding:10px 12px;border-radius:10px;background:#3a2020;font-weight:600}
#durum.ok{background:#1c3527}
#pad{position:relative;width:230px;height:230px;margin:2px auto;border-radius:50%;background:#1e252d;border:2px solid #33404d;touch-action:none}
#top{position:absolute;left:75px;top:75px;width:80px;height:80px;border-radius:50%;background:#3d8bfd;pointer-events:none}
label{display:grid;grid-template-columns:auto 1fr auto;gap:10px;align-items:center}
input{width:100%}
.g{display:grid;grid-template-columns:1fr 1fr;gap:8px}
button{min-height:48px;border:0;border-radius:10px;background:#28323d;color:inherit;font:600 15px inherit;font-family:inherit}
button:active{background:#3a4856}
button:disabled{opacity:.4}
#basla{grid-column:1/-1;background:#1f7a46}
table{width:100%;border-collapse:collapse;font-size:14px}
td{padding:4px 0;border-bottom:1px solid #252e37}td:last-child{text-align:right;font-variant-numeric:tabular-nums}
h2{font-size:14px;margin:4px 0 0;color:#9fb0c0;font-weight:600}
</style></head><body><main>
<div id="durum">Robota bağlanılıyor</div>
<div id="pad"><div id="top"></div></div>
<label>Hız <input id="hiz" type="range" min="30" max="100" value="60"><span id="hizY">60</span></label>
<div class="g"><button data-k="Y">Çatal yukarı</button><button data-k="A">Çatal aşağı</button></div>
<h2>Haritalama</h2>
<div class="g">
<button data-k="Z">Alanı kaydet</button><button data-k="K">Kutuyu kaydet</button>
<button data-k="1">Engel 1. uç</button><button data-k="2">Engel 2. uç</button>
<button data-k="S" data-sor="Harita silinsin mi?">Haritayı sil</button><button disabled id="hb">Harita boş</button>
<button data-k="G" id="basla" data-sor="Robot otonom göreve geçecek ve telefondan durdurulamayacak. Başlasın mı?">Görevi başlat</button>
</div>
<h2>Sensörler</h2>
<table id="tb"></table>
</main><script>
var i=0,d=0,mesgul=false,pad=document.getElementById('pad'),tp=document.getElementById('top'),
hiz=document.getElementById('hiz'),hizY=document.getElementById('hizY'),du=document.getElementById('durum'),basili=null;
var AD=['Manuel','Kutu arıyor','Kutuya yaklaşıyor','Kutuyu alıyor','Alanı arıyor','Alana yaklaşıyor','Hizalanıyor','Kutuyu bırakıyor','Görev bitti'];
hiz.oninput=function(){hizY.textContent=hiz.value};
function tut(e){var r=pad.getBoundingClientRect(),x=(e.clientX-r.left)/r.width*2-1,y=(e.clientY-r.top)/r.height*2-1,m=Math.hypot(x,y);
if(m>1){x/=m;y/=m}tp.style.left=(75+x*75)+'px';tp.style.top=(75+y*75)+'px';
if(Math.abs(x)<.12)x=0;if(Math.abs(y)<.12)y=0;var k=hiz.value/100;i=Math.round(-y*100*k);d=Math.round(x*70*k)}
function birak(){basili=null;i=d=0;tp.style.left=tp.style.top='75px'}
pad.addEventListener('pointerdown',function(e){basili=e.pointerId;pad.setPointerCapture(e.pointerId);tut(e)});
pad.addEventListener('pointermove',function(e){if(basili===e.pointerId)tut(e)});
['pointerup','pointercancel','lostpointercapture'].forEach(function(n){pad.addEventListener(n,birak)});
document.addEventListener('visibilitychange',function(){if(document.hidden)birak()});
function cm(v){return v>=999?'boş':v+' cm'}
function goster(j){var t=j.t.split(','),u=j.u.split(','),gor=t.length>1&&+t[1]>0,ok=j.yas<1500||(gor&&j.yas<90000);
du.className=ok?'ok':'';du.textContent=!ok?"Mega'dan veri gelmiyor (robot açık mı, CALISMA_MODU 2 mi?)":(AD[+t[1]]||'')+(j.bekliyor?' (komut işleniyor)':'');
var s=[];if(t.length>7)s.push(['Konum',t[2]+', '+t[3]+' mm'],['Yön',t[4]+'°'],['Jiroskop',+t[5]?'hazır':'YOK'],['Bırakılan kutu',t[6]],['Kutu taşıyor',+t[7]?'evet':'hayır']);
if(u.length>9){s.push(['Ultrasonik sol / sağ',cm(+u[2])+' / '+cm(+u[3])],['Çizgi sol / sağ',(+u[4]?'VAR':'yok')+' / '+(+u[5]?'VAR':'yok')],
['Kutu (genişlik)',+u[6]?u[6]+' px':'yok'],['Kart (genişlik)',+u[7]?u[7]+' px':'yok'],['Engel şeridi',+u[8]?u[8]+' px':'yok']);
var h=+u[9],p=[];if(h&1)p.push('alan');if(h&2)p.push('uç 1');if(h&4)p.push('uç 2');if(+u[10])p.push(u[10]+' kutu');document.getElementById('hb').textContent=p.length?p.join(', '):'Harita boş'}
document.getElementById('tb').innerHTML=s.map(function(x){return'<tr><td>'+x[0]+'</td><td>'+x[1]+'</td></tr>'}).join('');
document.querySelectorAll('[data-k]').forEach(function(b){b.disabled=gor||j.bekliyor||!ok})}
function iste(yol){var c=new AbortController(),z=setTimeout(function(){c.abort()},600);
return fetch(yol,{signal:c.signal,cache:'no-store'}).then(function(r){clearTimeout(z);return r.json().then(function(j){goster(j);
if(r.status==409&&yol[1]=='v'){du.className='';du.textContent='Başka bir telefon sürüyor'}})}).catch(function(){clearTimeout(z);du.className='';du.textContent='Robot ağına bağlı değil (MECE309-Robot)'})}
setInterval(function(){if(mesgul)return;mesgul=true;iste('/v?i='+i+'&d='+d).then(function(){mesgul=false})},100);
document.querySelectorAll('[data-k]').forEach(function(b){b.onclick=function(){if(b.dataset.sor&&!confirm(b.dataset.sor))return;birak();iste('/k?c='+b.dataset.k)}});
</script></body></html>)HTML";
