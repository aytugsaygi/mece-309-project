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
#basla,.gen{grid-column:1/-1}#basla,#devam{background:#1f7a46}
#dur{position:sticky;top:calc(6px + env(safe-area-inset-top));z-index:2;min-height:76px;background:#d62828;font-size:24px;letter-spacing:.06em}#dur:active{background:#ff5252}
.gizli{display:none}
#har{width:100%;height:auto;border-radius:10px;background:#1a2027}
.ac{font-size:13px;color:#9fb0c0}.ac i{display:inline-block;width:10px;height:10px;border-radius:2px;margin:0 4px 0 8px}
table{width:100%;border-collapse:collapse;font-size:14px}
td{padding:4px 0;border-bottom:1px solid #252e37}td:last-child{text-align:right;font-variant-numeric:tabular-nums}
h2{font-size:14px;margin:4px 0 0;color:#9fb0c0;font-weight:600}
</style></head><body><main>
<div id="durum">Robota bağlanılıyor</div>
<button id="dur">DURDUR</button>
<div id="pad"><div id="top"></div></div>
<label>Hız <input id="hiz" type="range" min="30" max="100" value="60"><span id="hizY">60</span></label>
<div class="g"><button data-k="Y">Çatal yukarı</button><button data-k="A">Çatal aşağı</button></div>
<div class="g gizli" id="dp"><button id="devam" class="gen" data-k="R" data-sor="Robot göreve kendiliğinden devam edecek. Hazır mı?">Göreve devam et</button>
<button data-k="B" data-sor="Görev bitirilip manuel moda geçilsin mi?" class="gen">Görevi bitir</button></div>
<h2>Düzeltme (robota elle müdahale ettiyseniz)</h2>
<div class="g"><button data-k="T" class="gen" id="tb2">Çatalda kutu: yok</button><button data-k="M">Bırakılan −1</button><button data-k="N">Bırakılan +1</button></div>
<h2>Harita</h2>
<canvas id="har" width="720" height="520"></canvas>
<div class="ac"><i style="background:#3d8bfd"></i>robot <i style="background:#ff5a5a"></i>kutu <i style="background:#f2b134"></i>engel <i style="background:#3fbf74"></i>bırakma alanı</div>
<div class="g">
<button data-k="Z">Alanı kaydet</button><button data-k="K">Kutuyu kaydet</button>
<button data-k="1">Engel 1. uç</button><button data-k="2">Engel 2. uç</button>
<button data-k="H" data-sor="Harita robotun hafızasına yazılacak. Robotun ŞU AN durduğu yer ve yön başlangıç noktası olur, yeri bantla işaretleyin. Kaydedilsin mi?">Haritayı kaydet</button>
<button data-k="L" id="yk" data-sor="Robot, haritayı kaydettiğiniz noktada ve aynı yöne bakıyor mu?">Kayıtlı haritayı yükle</button>
<button data-k="S" data-sor="Ekrandaki harita silinsin mi? Kaydettiğiniz harita durur.">Haritayı sil</button><button disabled id="hb">Harita boş</button>
<button data-k="G" id="basla" data-sor="Robot otonom göreve geçecek. DURDUR ile istediğiniz an durdurabilirsiniz. Başlasın mı?">Görevi başlat</button>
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
function goster(j){var t=j.t.split(','),u=j.u.split(','),g=t.length>8?+t[8]:0,gor=g==1,ok=j.yas<1500;
du.className=ok?'ok':'';du.textContent=!ok?"Mega'dan veri gelmiyor (robot açık mı, CALISMA_MODU 0 ya da 2 mi?)":(g==2?'DURDURULDU, kontrol sizde':g==1?'GÖREV: '+(AD[+t[1]]||''):'Manuel')+(j.bekliyor?' (komut işleniyor)':'');
document.getElementById('dp').className=g==2?'g':'g gizli';document.getElementById('basla').className=g?'gizli':'';document.getElementById('tb2').textContent='Çatalda kutu: '+(+t[7]?'VAR':'yok');
var s=[];if(t.length>7)s.push(['Konum',t[2]+', '+t[3]+' mm'],['Yön',t[4]+'°'],['Jiroskop',+t[5]&1?'hazır':'YOK'],['Enkoder',+t[5]&2?'SAYMIYOR':+t[5]&4?'çalışıyor':'henüz dönmedi'],['Bırakılan kutu',t[6]],['Kutu taşıyor',+t[7]?'evet':'hayır']);
if(u.length>9){s.push(['Ultrasonik sol / sağ',cm(+u[2])+' / '+cm(+u[3])],['Çizgi sol / sağ',(+u[4]?'VAR':'yok')+' / '+(+u[5]?'VAR':'yok')],
['Kutu (genişlik)',+u[6]?u[6]+' px':'yok'],['Kart (genişlik)',+u[7]?u[7]+' px':'yok'],['Engel şeridi',+u[8]?u[8]+' px':'yok']);
var h=+u[9],p=[];if(h&1)p.push('alan');if(h&2)p.push('uç 1');if(h&4)p.push('uç 2');if(+u[10])p.push(u[10]+' kutu');document.getElementById('hb').textContent=p.length?p.join(', '):'Harita boş'}
ciz(t,j.h||'');
document.getElementById('tb').innerHTML=s.map(function(x){return'<tr><td>'+x[0]+'</td><td>'+x[1]+'</td></tr>'}).join('');
document.querySelectorAll('[data-k]').forEach(function(b){b.disabled=gor||j.bekliyor||!ok});
if(!(u.length>9&&+u[9]&8)||g)document.getElementById('yk').disabled=true}
function ciz(t,h){var c=document.getElementById('har'),g=c.getContext('2d'),L=c.width,B=c.height,o=h.split(';').map(function(s){return s.split(',').map(Number)}).filter(function(a){return a.length>5&&a[2]}),
r=t.length>7?[+t[2],+t[3],+t[4]*Math.PI/180]:[0,0,0],n=[[r[0]-600,r[1]-600],[r[0]+600,r[1]+600]];
o.forEach(function(a){var m=a[1]==8?650:300;n.push([a[3]-m,a[4]-m],[a[3]+m,a[4]+m])});
var X=n.map(function(p){return p[0]}),Y=n.map(function(p){return p[1]}),x0=Math.min.apply(0,X),x1=Math.max.apply(0,X),y0=Math.min.apply(0,Y),y1=Math.max.apply(0,Y),
k=Math.min(L/(y1-y0),B/(x1-x0)),px=function(x,y){return[L/2-(y-(y0+y1)/2)*k,B/2-(x-(x0+x1)/2)*k]};
g.clearRect(0,0,L,B);g.strokeStyle='#27313b';g.lineWidth=1;
for(var q=Math.floor((y0-3000)/500)*500;q<y1+3000;q+=500){var a=px(0,q)[0];g.beginPath();g.moveTo(a,0);g.lineTo(a,B);g.stroke()}
for(q=Math.floor((x0-3000)/500)*500;q<x1+3000;q+=500){a=px(q,0)[1];g.beginPath();g.moveTo(0,a);g.lineTo(L,a);g.stroke()}
function kare(x,y,t,ar,on,yan){[[ar,-yan],[on,-yan],[on,yan],[ar,yan]].forEach(function(v,i){var p=px(x+v[0]*Math.cos(t)-v[1]*Math.sin(t),y+v[0]*Math.sin(t)+v[1]*Math.cos(t));if(i)g.lineTo(p[0],p[1]);else{g.beginPath();g.moveTo(p[0],p[1])}});g.closePath()}
var e=o.filter(function(a){return a[1]==6||a[1]==7});
o.forEach(function(a){if(a[1]==8){if(a[2]==1){kare(a[3],a[4],a[5]*Math.PI/180,0,500,250);g.strokeStyle='#3fbf74';g.lineWidth=5;g.stroke()}else{kare(a[3],a[4],0,-60,60,60);g.fillStyle='#3fbf74';g.fill()}}});
if(e.length==2){var p=px(e[0][3],e[0][4]),s=px(e[1][3],e[1][4]);g.strokeStyle='#f2b134';g.lineWidth=Math.max(8,100*k);g.beginPath();g.moveTo(p[0],p[1]);g.lineTo(s[0],s[1]);g.stroke()}
e.forEach(function(a){kare(a[3],a[4],0,-60,60,60);g.fillStyle='#f2b134';g.fill()});
o.forEach(function(a){if(a[1]<6){kare(a[3],a[4],0,-50,50,50);g.fillStyle=a[2]==2?'#6b3a3a':'#ff5a5a';g.fill()}});
kare(r[0],r[1],r[2],-100,100,80);g.fillStyle='#3d8bfd';g.fill();kare(r[0],r[1],r[2],100,230,18);g.fill()}
function iste(yol){var c=new AbortController(),z=setTimeout(function(){c.abort()},600);
return fetch(yol,{signal:c.signal,cache:'no-store'}).then(function(r){clearTimeout(z);return r.json().then(function(j){goster(j);
if(r.status==409&&yol[1]=='v'){du.className='';du.textContent='Başka bir telefon sürüyor'}})}).catch(function(){clearTimeout(z);du.className='';du.textContent='Robot ağına bağlı değil (MECE309-Robot)'})}
setInterval(function(){if(mesgul)return;mesgul=true;iste('/v?i='+i+'&d='+d).then(function(){mesgul=false})},100);
document.querySelectorAll('[data-k]').forEach(function(b){b.onclick=function(){if(b.dataset.sor&&!confirm(b.dataset.sor))return;birak();iste('/k?c='+b.dataset.k)}});
var dt=0;function durdur(){birak();dt=20;dene()}
function dene(){if(dt--<=0)return;var c=new AbortController(),z=setTimeout(function(){c.abort()},400);
fetch('/d',{signal:c.signal,cache:'no-store'}).then(function(r){clearTimeout(z);dt=0;return r.json()}).then(goster).catch(function(){clearTimeout(z);setTimeout(dene,50)})}
document.getElementById('dur').addEventListener('pointerdown',function(e){e.preventDefault();durdur()});
var tus={};function klavye(){if(basili!==null)return;var k=hiz.value/100;i=Math.round(((tus.ArrowUp?1:0)-(tus.ArrowDown?1:0))*100*k);d=Math.round(((tus.ArrowRight?1:0)-(tus.ArrowLeft?1:0))*70*k)}
addEventListener('keydown',function(e){if(e.code=='Space'){e.preventDefault();durdur()}else if(/^Arrow/.test(e.key)){e.preventDefault();tus[e.key]=1;klavye()}});
addEventListener('keyup',function(e){if(/^Arrow/.test(e.key)){tus[e.key]=0;klavye()}});addEventListener('blur',function(){tus={};birak()});
</script></body></html>)HTML";
