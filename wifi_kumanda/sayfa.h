// Telefonda açılan arayüz: Sür, Harita, Test, Ayar
// Ayarların sırası Mega'daki ayarlar.h içindeki AyarNo ile aynı olmalı.
#pragma once
const char SAYFA[] PROGMEM = R"HTML(<!doctype html>
<html lang="tr"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover,user-scalable=no">
<meta name="theme-color" content="#dfe5e3">
<title>MECE-309 Robot</title>
<style>
:root{--zemin:#dfe5e3;--kagit:#f8faf9;--cizgi:#c3cdca;--murekkep:#14282e;--soluk:#52666b;--robot:#0b5f78;--kutu:#cf2e2a;--engel:#b97700;--alan:#1f7d4c}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent;-webkit-user-select:none;user-select:none;-webkit-touch-callout:none}
html,body{margin:0;background:var(--zemin);color:var(--murekkep);font:16px/1.4 "Avenir Next","Roboto",system-ui,sans-serif;overscroll-behavior:none}
main{max-width:480px;margin:auto;padding:0 16px calc(172px + env(safe-area-inset-bottom))}
#ust{position:sticky;top:0;z-index:3;background:var(--zemin);margin:0 -16px;padding:calc(10px + env(safe-area-inset-top)) 16px 10px;display:flex;gap:10px;align-items:center;font-weight:600;min-height:48px}
#ust i{flex:none;width:12px;height:12px;border-radius:50%;background:var(--kutu)}
#ust.ok i{background:var(--alan)}#ust.is i{background:var(--engel)}
h2{font-size:19px;font-weight:600;margin:26px 0 8px;line-height:1.25}
p{margin:0 0 10px;color:var(--soluk);font-size:14.5px}
section{display:none}section.ac{display:block}
canvas{display:block;width:100%;height:auto;background:var(--kagit);border:1px solid var(--cizgi)}
#saha{border-width:0 0 1px;margin:0 -16px;width:calc(100% + 32px)}
button{font:600 16px/1.2 "Avenir Next","Roboto",system-ui,sans-serif;color:var(--murekkep);background:var(--kagit);border:1px solid var(--cizgi);border-radius:8px;min-height:48px;padding:8px 14px}
button:active{background:#cfd9d6}button:disabled{opacity:.42}
button:focus-visible,input:focus-visible{outline:3px solid var(--robot);outline-offset:2px}
.ana{background:var(--robot);border-color:var(--robot);color:#fff;width:100%;min-height:56px;font-size:18px}.ana:active{background:#084a5e}
/* sabit alt kısım */
#alt{position:fixed;z-index:4;left:0;right:0;bottom:0;background:var(--kagit);border-top:1px solid var(--cizgi);padding:10px 16px env(safe-area-inset-bottom)}
#alt>div{max-width:448px;margin:auto}
#dur{width:100%;min-height:72px;font-size:26px;font-weight:700;background:var(--kutu);border:0;color:#fff;border-radius:8px}#dur:active{background:#9d1b18}
#sek{display:grid;grid-template-columns:repeat(4,1fr)}
#sek button{background:none;border:0;border-radius:0;min-height:54px;color:var(--soluk);padding:0}
#sek button[aria-selected=true]{color:var(--robot);box-shadow:inset 0 -4px 0 var(--robot)}
/* sürüş */
#sur{display:grid;grid-template-columns:1fr 92px;gap:20px;align-items:center;margin-top:18px}
#pad{position:relative;width:100%;max-width:236px;aspect-ratio:1;margin:auto;border-radius:50%;background:var(--kagit);border:1px solid var(--cizgi);touch-action:none}
#pad:before,#pad:after{content:"";position:absolute;background:var(--cizgi)}#pad:before{left:50%;top:9%;bottom:9%;width:1px}#pad:after{top:50%;left:9%;right:9%;height:1px}
#top{position:absolute;z-index:1;left:50%;top:50%;width:36%;height:36%;margin:-18% 0 0 -18%;border-radius:50%;background:var(--robot);pointer-events:none}
#direk{position:relative;height:212px;display:flex;flex-direction:column;justify-content:space-between}
#direk:before{content:"";position:absolute;left:50%;top:52px;bottom:52px;width:6px;margin-left:-3px;background:var(--cizgi)}
#cat{position:absolute;left:10px;right:10px;height:8px;background:var(--engel);bottom:60px;transition:bottom .25s}
.kay{display:grid;grid-template-columns:auto 1fr 3ch;gap:12px;align-items:center;margin-top:14px;font-weight:600}
input[type=range]{width:100%;accent-color:var(--robot);height:32px}
#kay4{display:none;grid-template-columns:repeat(4,1fr);gap:8px;margin-top:12px}#kay4 button{padding:8px 2px;font-size:15px;min-height:58px}#kay4 small{display:block;font-weight:400;font-size:12.5px;color:var(--soluk);margin-top:3px}#kay4 .var{color:var(--alan);font-weight:600}
/* satırlar */
.sat{display:grid;grid-template-columns:1fr auto;gap:4px 12px;align-items:center;padding:12px 0;border-top:1px solid var(--cizgi)}
.sat b{font-weight:600}.sat small{display:block;color:var(--soluk);font-size:14px;line-height:1.35}.sat .var{color:var(--alan);font-weight:600}.sat button{min-width:96px}
.iki{display:grid;grid-template-columns:1fr 1fr;gap:10px;margin-top:12px}
.kon{display:grid;grid-template-columns:1fr 1fr;gap:4px 16px;margin:10px 0 14px;font-size:15px}
.kon span:before{content:"";display:inline-block;width:10px;height:10px;border-radius:50%;margin-right:8px;background:var(--kutu)}.kon .iyi:before{background:var(--alan)}
.say{display:grid;grid-template-columns:48px 5.4ch 48px;align-items:center;text-align:center;font-weight:600;font-variant-numeric:tabular-nums}.say button{min-width:0;padding:0;font-size:22px}
.olc{display:flex;gap:10px;grid-column:1/-1}.olc input{flex:1;min-width:0;font:inherit;padding:0 12px;min-height:48px;border:1px solid var(--cizgi);border-radius:8px;background:#fff;color:inherit;-webkit-user-select:text;user-select:text}
#bil{position:fixed;z-index:5;left:16px;right:16px;bottom:calc(150px + env(safe-area-inset-bottom));max-width:448px;margin:auto;background:var(--murekkep);color:#fff;padding:12px 14px;border-radius:8px;display:none}
.gizli{display:none!important}
@media(prefers-reduced-motion:reduce){*{transition:none!important}}
</style></head><body><main>
<div id="ust"><i></i><span id="du">Robota bağlanılıyor</span></div>
<canvas id="saha" width="960" height="560" aria-label="Sahanın planı"></canvas>

<div id="kay4"><button data-k="Z">Alan<small id="m0"></small></button><button data-k="K" id="kk">Kutu<small id="m1"></small></button><button data-k="1">Engel ucu<small id="m2"></small></button><button data-k="2">Öbür ucu<small id="m3"></small></button></div>
<div id="surus"><div id="sur"><div id="pad"><div id="top"></div></div>
<div id="direk"><button data-k="Y">Kaldır</button><div id="cat"></div><button data-k="A">İndir</button></div></div>
<label class="kay">Hız <input id="hiz" type="range" min="30" max="100" value="60"><span id="hizY">60</span></label></div>

<section id="s0">
<div id="bekle"><h2>Görev</h2><div class="kon" id="kon"></div>
<button class="ana" data-k="G" data-sor="Robot kendi başına yürüyecek. Çevresi boş mu?">Görevi başlat</button></div>
<div id="ara" class="gizli"><h2>Görev duraklatıldı</h2><p>Robotu istediğin yere sürebilirsin. Devam edince kaldığı yerden sürer.</p>
<button class="ana" data-k="R" data-sor="Robot kendi başına yürümeye devam edecek. Hazır mı?">Göreve devam et</button>
<div class="iki"><button data-k="T" id="tas">Çatal boş</button><button data-k="B" data-sor="Görev bitirilsin mi?">Görevi bitir</button></div>
<div class="sat" style="margin-top:12px"><div><b>Bırakılan kutu</b><small>Elle müdahale ettiysen düzelt</small></div><div class="say"><button data-k="M" aria-label="Azalt">−</button><span id="brk">0</span><button data-k="N" aria-label="Artır">+</button></div></div></div>
<div id="surer" class="gizli"><h2>Görev sürüyor</h2><p id="gor"></p><p>Kolu oynatırsan ya da DURDUR'a basarsan kontrol sana geçer.</p></div>
</section>

<section id="s1">
<h2>Nerede durup kaydedeceksin</h2>
<div class="sat"><div><b>Alan</b><small>Ön çizgiye 10 cm kala, ortasında, alana bakarken. Robot çizgiye kendisi hizalanır.</small></div></div>
<div class="sat"><div><b>Kutu</b><small>Kutuya yaklaşık 50 cm kala, kamera onu görürken. Üç kutu için ayrı ayrı bas.</small></div></div>
<div class="sat"><div><b>Engel ucu ve öbür ucu</b><small>Engelin ucu tekerlerin 25 cm önündeyken, iki uç için birer kez.</small></div></div>
<h2>Robotun hafızası</h2><p>Kaydederken robotun durduğu yer ve baktığı yön başlangıç noktası olur. Yere bantla işaretle. Haritayı yüklerken robot aynı yerde ve aynı yönde durmalı.</p>
<button class="ana" data-k="H" id="hk" data-sor="Robot şu an başlangıç noktasında mı? Bu yer ve yön haritayla birlikte saklanacak.">Haritayı kaydet</button>
<div class="iki"><button data-k="L" id="yk" data-sor="Robot başlangıç noktasında ve aynı yöne mi bakıyor?">Haritayı yükle</button><button data-k="S" data-sor="Ekrandaki harita silinsin mi? Hafızadaki kayıt durur.">Ekranı temizle</button></div>
</section>

<section id="s2">
<h2>Kameranın gördüğü</h2><canvas id="kam" width="640" height="480" aria-label="Kameranın gördüğü nesneler"></canvas><p id="kamY" style="margin-top:8px"></p>
<h2>Sensörler</h2><canvas id="sen" width="960" height="800" aria-label="Robotun sensörleri"></canvas>
<div class="sat"><div><b>Çizgi eşiği</b><small id="ceY">Üç sensörü de bandın üstüne getir</small></div><button id="ceB">Ayarla</button></div>
<h2>Hareket testleri</h2>
<div class="sat"><div><b>Motorlar</b><small>Tekerler havada. Sırayla sol ileri, sol geri, sağ ileri, sağ geri döner</small></div><button data-k="E" data-sor="Tekerler havada mı?">Başlat</button></div>
<div class="sat"><div><b>Kutuyu takip et</b><small>Kutuyu 1 m önüne koy, robot ona dönüp yaklaşmalı</small></div><button data-k="P" data-sor="Robot yerde ve önü boş mu?">Başlat</button></div>
<div class="sat"><div><b>Düz gitme</b><small>500 mm gitmeli. Gittiği mesafeyi ölçüp yaz</small></div><button data-k="F" data-sor="Robotun önünde 1 m boşluk var mı?">Başlat</button>
<div class="olc"><input id="o1" inputmode="numeric" placeholder="Ölçtüğün mm"><button id="b1">Düzelt</button></div></div>
<div class="sat"><div><b>Dönüş</b><small>Sola tam tur atmalı. Kaç derece döndüğünü yaz</small></div><button data-k="O" data-sor="Robotun çevresi boş mu?">Başlat</button>
<div class="olc"><input id="o2" inputmode="numeric" placeholder="Döndüğü derece"><button id="b2">Düzelt</button></div></div>
<h2>Kamera mesafesi</h2>
<div class="sat"><div><b>Kutu</b><small>Kutuyu kameranın tam 50 cm önüne koy</small></div><button id="q1">Ayarla</button></div>
<div class="sat"><div><b>Kart</b><small>Kartı kameranın tam 100 cm önüne, karşısına koy</small></div><button id="q2">Ayarla</button></div>
<div class="sat"><div><b>Engel sınırı</b><small>Çatalda kutu varken engeli kutunun 15 cm önüne koy</small></div><button id="q3">Ayarla</button></div>
</section>

<section id="s3"><div id="ay"></div>
<h2>Sıfırla</h2><p id="ayK"></p><button data-k="X" style="width:100%" data-sor="Bütün ayarlar koddaki varsayılan değerlere dönsün mü?">Varsayılana dön</button></section>
</main>
<div id="bil" role="status"></div>
<div id="alt"><div><button id="dur">DURDUR</button><div id="sek" role="tablist"><button role="tab">Sür</button><button role="tab">Harita</button><button role="tab">Test</button><button role="tab">Ayar</button></div></div></div>
<script>
var $=function(i){return document.getElementById(i)},i=0,d=0,mesgul=false,basili=null,sekme=0,T=[],U=[],B=[],Se=[],H=[],A=[],canli=false,yerel={},R={r:'#0b5f78',k:'#cf2e2a',e:'#b97700',a:'#1f7d4c',c:'#c3cdca',s:'#52666b',m:'#14282e'};
var AD=['Bekliyor','Kutu arıyor','Kutuya yaklaşıyor','Kutuyu alıyor','Bırakma alanını arıyor','Bırakma alanına gidiyor','Çizgiye hizalanıyor','Kutuyu bırakıyor','Görev bitti'];
/* [sıra, ad, açıklama, adım, bölen, birim] bölen 0: açık/kapalı */
var AY=[['Çatal'],[0,'Alt açı','Kutunun altına girdiği yer',1,1,'°'],[1,'Üst açı','Kutunun yerden kalktığı yer',1,1,'°'],[13,'Son ilerleme','Çatalı kutunun altına sokan yol',5,1,'mm'],
['Motorlar'],[3,'Sol motoru ters çevir','',1,0],[4,'Sağ motoru ters çevir','',1,0],[6,'Sağ motor gücü','Sola kayıyorsa azalt, sağa kayıyorsa artır',1,1,'%'],[11,'En düşük güç','Tekerin dönmeye başladığı değer',5,1,''],[19,'Kumanda hızı','',5,1,'%'],
['HuskyLens ID numaraları'],[20,'Kutu','',1,1,''],[23,'Farklı renkli kutu','0: ayrı öğretilmedi',1,1,''],[21,'Engel','',1,1,''],[22,'Bırakma alanı kartı','',1,1,''],
['Kamera'],[12,'Kutuya son yaklaşma','Kutu bu genişlikteyken çatalı sokar',2,1,'px'],[15,'Karta yaklaşma','Kart bu genişlikteyken alan yakındır',1,1,'px'],[14,'Engel sınırı','Engelin tamamı öğretildiyse 195, şerit 125',5,1,'px'],[16,'Kutu mesafe sabiti','',5,1,''],[17,'Kart genişlik sabiti','',5,1,''],[18,'Kart yükseklik sabiti','',5,1,''],
['Ölçü ve sensör'],[2,'Çizgi eşiği','',10,1,''],[7,'Teker çapı','',1,10,'mm'],[8,'Tekerler arası','',5,10,'mm'],[9,'Jiroskop çarpanı','',1,1000,''],[5,'Jiroskopu ters çevir','Sola dönünce açı azalıyorsa',1,0],[10,'En yüksek hız','',10,1,'mm/s']];
function yaz(m){var b=$('bil');b.textContent=m;b.style.display='block';clearTimeout(b.z);b.z=setTimeout(function(){b.style.display='none'},4500)}
function sec(n){sekme=n;[0,1,2,3].forEach(function(k){$('s'+k).className=k==n?'ac':'';$('sek').children[k].setAttribute('aria-selected',k==n)});$('saha').className=$('surus').className=n>1?'gizli':'';$('kay4').style.display=n==1?'grid':'none';scrollTo(0,0);birak();ciz()}
[].forEach.call($('sek').children,function(b,n){b.onclick=function(){sec(n)}});
/* ayar listesi */
$('ay').innerHTML=AY.map(function(a){if(a.length==1)return'<h2>'+a[0]+'</h2>';return'<div class="sat"><div><b>'+a[1]+'</b>'+(a[2]?'<small>'+a[2]+'</small>':'')+'</div>'+(a[4]?'<div class="say"><button data-a="'+a[0]+'" data-y="-'+a[3]+'" aria-label="'+a[1]+' azalt">−</button><span id="v'+a[0]+'">?</span><button data-a="'+a[0]+'" data-y="'+a[3]+'" aria-label="'+a[1]+' artır">+</button></div>':'<button data-a="'+a[0]+'" data-y="0" id="v'+a[0]+'">?</button>')+'</div>'}).join('');
/* Ayar değişikliği: hızlı basışlar biriktirilir, son değer gönderilir */
function ayarla(n,v){if(isNaN(v))return;yerel[n]={v:Math.round(v),t:Date.now(),g:0};ayarYaz()}
function ayarYaz(){AY.forEach(function(a){if(a.length==1)return;var n=a[0],e=$('v'+n),v=yerel[n]?yerel[n].v:A[n];e.textContent=v===undefined?'?':a[4]?(v/a[4]).toFixed(a[4]>100?3:a[4]>1?1:0)+(a[5]=='°'||a[5]=='%'?a[5]:''):v?'Açık':'Kapalı'})}
setInterval(function(){var su=Date.now();for(var n in yerel){var y=yerel[n];if(A[n]==y.v){delete yerel[n];continue}if(y.g&&su-y.g>9000){delete yerel[n];ayarYaz();yaz('Ayar robota ulaşmadı ya da sınırın dışında.');continue}if(!y.g&&su-y.t>350&&!J.bekliyor&&canli&&T[8]!=1&&!(T[5]&16)){y.g=su;iste('/a?n='+n+'&v='+y.v).then(function(s){if(s!=200)y.g=0});return}}},150);
document.querySelectorAll('[data-a]').forEach(function(b){b.onclick=function(){var n=+b.dataset.a,v=yerel[n]?yerel[n].v:A[n];if(v===undefined)return yaz('Önce robota bağlan.');ayarla(n,b.dataset.y=='0'?(v?0:1):v+ +b.dataset.y)}});
/* sürüş kolu */
var pad=$('pad'),tp=$('top');$('hiz').oninput=function(){$('hizY').textContent=this.value};
function tut(e){var r=pad.getBoundingClientRect(),x=(e.clientX-r.left)/r.width*2-1,y=(e.clientY-r.top)/r.height*2-1,m=Math.hypot(x,y);if(m>1){x/=m;y/=m}
tp.style.left=50+x*32+'%';tp.style.top=50+y*32+'%';if(Math.abs(x)<.12)x=0;if(Math.abs(y)<.12)y=0;var k=$('hiz').value/100;i=Math.round(-y*100*k);d=Math.round(x*70*k)}
function birak(){basili=null;i=d=0;tp.style.left=tp.style.top='50%'}
pad.addEventListener('pointerdown',function(e){basili=e.pointerId;pad.setPointerCapture(e.pointerId);tut(e)});
pad.addEventListener('pointermove',function(e){if(basili===e.pointerId)tut(e)});
['pointerup','pointercancel','lostpointercapture'].forEach(function(n){pad.addEventListener(n,birak)});
document.addEventListener('visibilitychange',function(){if(document.hidden)birak()});
/* çizimler */
function yazi(g,s,x,y,r,b,h){g.fillStyle=r;g.font='600 '+b+'px "Avenir Next",Roboto,system-ui,sans-serif';g.textAlign=h||'left';g.fillText(s,x,y)}
function ciz(){if(sekme<2)saha();else if(sekme==2){kamera();sensor()}}
function saha(){var c=$('saha'),g=c.getContext('2d'),L=c.width,Y0=c.height,o=H.filter(function(a){return a.length>5&&a[2]}),r=T.length>7?[T[2],T[3],T[4]*Math.PI/180]:[0,0,0],n=[[r[0]-650,r[1]-650],[r[0]+650,r[1]+650]];
o.forEach(function(a){var m=a[1]==8?700:350;n.push([a[3]-m,a[4]-m],[a[3]+m,a[4]+m])});
var X=n.map(function(p){return p[0]}),Y=n.map(function(p){return p[1]}),x0=Math.min.apply(0,X),x1=Math.max.apply(0,X),y0=Math.min.apply(0,Y),y1=Math.max.apply(0,Y),k=Math.min(L/(y1-y0),Y0/(x1-x0)),
px=function(x,y){return[L/2-(y-(y0+y1)/2)*k,Y0/2-(x-(x0+x1)/2)*k]},q,a;
g.clearRect(0,0,L,Y0);g.strokeStyle='#e3e9e7';g.lineWidth=2;
for(q=Math.floor((y0-4000)/500)*500;q<y1+4000;q+=500){a=px(0,q)[0];g.beginPath();g.moveTo(a,0);g.lineTo(a,Y0);g.stroke()}
for(q=Math.floor((x0-4000)/500)*500;q<x1+4000;q+=500){a=px(q,0)[1];g.beginPath();g.moveTo(0,a);g.lineTo(L,a);g.stroke()}
function kare(x,y,t,ar,on,yan){[[ar,-yan],[on,-yan],[on,yan],[ar,yan]].forEach(function(v,j){var p=px(x+v[0]*Math.cos(t)-v[1]*Math.sin(t),y+v[0]*Math.sin(t)+v[1]*Math.cos(t));if(j)g.lineTo(p[0],p[1]);else{g.beginPath();g.moveTo(p[0],p[1])}});g.closePath()}
o.forEach(function(a){if(a[1]!=8)return;if(a[2]==1){kare(a[3],a[4],a[5]*Math.PI/180,0,500,250);g.strokeStyle=R.a;g.lineWidth=8;g.stroke()}else{kare(a[3],a[4],0,-60,60,60);g.fillStyle=R.a;g.fill()}});
var e=o.filter(function(a){return a[1]==6||a[1]==7});if(e.length==2){var p=px(e[0][3],e[0][4]),s=px(e[1][3],e[1][4]);g.strokeStyle=R.e;g.lineWidth=Math.max(12,80*k);g.lineCap='round';g.beginPath();g.moveTo(p[0],p[1]);g.lineTo(s[0],s[1]);g.stroke()}else e.forEach(function(a){kare(a[3],a[4],0,-50,50,50);g.fillStyle=R.e;g.fill()});
o.forEach(function(a){if(a[1]>5)return;kare(a[3],a[4],0,-50,50,50);if(a[2]==2){g.strokeStyle=R.k;g.lineWidth=4;g.stroke()}else{g.fillStyle=R.k;g.fill()}});
kare(r[0],r[1],r[2],-100,100,80);g.fillStyle=R.r;g.fill();[-1,1].forEach(function(y){var t=r[2],u=[r[0]-y*30*Math.sin(t),r[1]+y*30*Math.cos(t)];kare(u[0],u[1],t,100,230,9);g.fill()});if(T[7]){kare(r[0]+155*Math.cos(r[2]),r[1]+155*Math.sin(r[2]),r[2],-50,50,50);g.fillStyle=R.k;g.fill()}
if(!o.length)yazi(g,sekme==1?'Kaydettiğin yerler burada görünecek':'Harita boş, robot sadece kamerayla gider',L/2,Y0-26,R.s,28,'center');else yazi(g,'Kareler 50 cm',24,Y0-24,R.s,26)}
function kamera(){var c=$('kam'),g=c.getContext('2d'),n=0;g.clearRect(0,0,640,480);g.strokeStyle=R.c;g.lineWidth=2;g.beginPath();g.moveTo(320,0);g.lineTo(320,480);g.stroke();
[[B.slice(6,10),R.e,'Engel'],[B.slice(10,14),R.a,'Kart'],[B.slice(2,6),R.k,'Kutu, ID '+B[1]]].forEach(function(b){var v=b[0];if(v.length<4||!v[2]||!(T[5]&8))return;n++;g.strokeStyle=b[1];g.lineWidth=6;g.strokeRect((v[0]-v[2]/2)*2,(v[1]-v[3]/2)*2,v[2]*2,v[3]*2);yazi(g,b[2],(v[0]-v[2]/2)*2+8,Math.max(30,(v[1]-v[3]/2)*2-10),b[1],28)});
$('kamY').textContent=!canli?'':!(T[5]&8)?'Kamera cevap vermiyor. HuskyLens I2C modunda mı, kabloları takılı mı?':n?'':'Öğretilen hiçbir nesne görünmüyor. ID numaraları Ayar sekmesinde.'}
function sensor(){var c=$('sen'),g=c.getContext('2d'),x=480,y=430;g.clearRect(0,0,960,800);if(Se.length<11){yazi(g,'Sensör bilgisi bekleniyor',480,400,R.s,30,'center');return}
function us(sx,sy,ac,cm,tx,ty,ad){var bos=cm>=999||cm<=0,u=bos?230:Math.min(230,40+cm*2.1),w=.22;g.beginPath();g.moveTo(sx,sy);g.arc(sx,sy,u,ac-w,ac+w);g.closePath();g.fillStyle=bos?'#e6ecea':cm<32?'#f0c9c6':'#cfe3e9';g.fill();yazi(g,bos?'boş':cm+' cm',tx,ty,!bos&&cm<32?R.k:R.m,34,'center');yazi(g,ad,tx,ty+32,R.s,25,'center')}
us(x-105,y-130,-Math.PI/2-.26,U[2],150,90,'Sol ultrasonik');us(x+105,y-130,-Math.PI/2+.26,U[3],810,90,'Sağ ultrasonik');us(x,y+140,Math.PI/2,Se[7],700,720,'Arka ultrasonik');
g.fillStyle=R.r;g.fillRect(x-110,y-130,220,270);g.fillStyle=R.m;g.fillRect(x-150,y-50,34,110);g.fillRect(x+116,y-50,34,110);g.fillStyle=R.r;g.fillRect(x-48,y-250,14,120);g.fillRect(x+34,y-250,14,120);
var es=A[2]||150;[[1,x-55,y-100,170,300,'Sol çizgi'],[3,x+55,y-100,790,300,'Sağ çizgi'],[5,x,y+110,240,700,'Arka çizgi']].forEach(function(q){var h=Se[q[0]],z=Se[q[0]+1],v=h>=0&&Math.abs(h-z)>es;g.beginPath();g.arc(q[1],q[2],17,0,7);g.fillStyle=h<0?'#8fa3a8':v?'#ffd34d':'#fff';g.fill();yazi(g,h<0?'takılı değil':v?'Çizgide':'Zeminde',q[3],q[4],v?R.e:R.m,34,'center');yazi(g,q[5]+(h<0?'':', '+h+' / '+z),q[3],q[4]+32,R.s,25,'center')});
yazi(g,Se[8],150,475,R.m,34,'center');yazi(g,'Sol enkoder',150,507,R.s,25,'center');yazi(g,Se[9],810,475,R.m,34,'center');yazi(g,'Sağ enkoder',810,507,R.s,25,'center');
yazi(g,T[5]&1?T[4]+'°':'yok',x,y+10,'#fff',40,'center');yazi(g,'Jiroskop',x,y+42,'#cfe3e9',25,'center')}
/* durum */
var J={};function sayi(s){return(s||'').split(',').map(Number)}
function goster(j){J=j;T=j.t?sayi(j.t):[];U=j.u?sayi(j.u):[];B=j.b?sayi(j.b):[];Se=j.s?sayi(j.s):[];H=(j.h||'').split(';').map(sayi);(j.a||'').split(';').forEach(function(s){var v=sayi(s);for(var n=2;n<v.length;n++)A[v[1]+n-2]=v[n]});
canli=j.yas<1500&&T.length>8;var g=canli?T[8]:0,is=j.bekliyor||T[5]&16,m=U[9]||0;
$('ust').className=!canli?'':is||g==1?'is':'ok';$('du').textContent=!canli?'Mega cevap vermiyor. Robotun pili açık mı?':g==1?AD[T[1]]:g==2?'Duraklatıldı, kontrol sende':is?'Komut uygulanıyor':T[1]==8?'Görev bitti, '+T[6]+' kutu bırakıldı':'Hazır, kontrol sende';
$('bekle').className=g?'gizli':'';$('ara').className=g==2?'':'gizli';$('surer').className=g==1?'':'gizli';$('gor').textContent=AD[T[1]]+'. '+(T[6]||0)+' kutu bırakıldı.';
$('tas').textContent=T[7]?'Çatalda kutu var':'Çatal boş';$('brk').textContent=T[6]||0;
var cz=U[4]||U[5];$('kon').innerHTML=[[T[5]&8,'Kamera çalışıyor','Kamera yok'],[T[5]&1,'Jiroskop hazır','Jiroskop yok'],[T[5]&4||!(T[5]&2),T[5]&4?'Enkoder çalışıyor':'Enkoder denenmedi','Enkoder saymıyor'],[!cz,'Zemin temiz','Çizgi görüyor'],[m&1,'Alan kayıtlı','Alan kayıtlı değil'],[U[10]>0,(U[10]||0)+' kutu kayıtlı','Kutu kayıtlı değil']].map(function(k){return'<span class="'+(canli&&k[0]?'iyi':'')+'">'+(k[0]?k[1]:k[2])+'</span>'}).join('');
[[0,m&1,'kayıtlı'],[1,U[10]>0,U[10]+' kayıtlı'],[2,m&2,'kayıtlı'],[3,m&4,'kayıtlı']].forEach(function(q){var e=$('m'+q[0]);e.textContent=q[1]?q[2]:'kaydet';e.className=q[1]?'var':''});
$('ayK').textContent=m&16?'Robot telefondan kaydettiğin değerleri kullanıyor.':'Robot koddaki varsayılan değerleri kullanıyor.';
if(Se.length>10&&A[1]!=A[0])$('cat').style.bottom=60+Math.max(0,Math.min(1,(Se[10]-A[0])/(A[1]-A[0])))*84+'px';
document.querySelectorAll('[data-k],[data-a],#ceB,#b1,#b2,#q1,#q2,#q3').forEach(function(b){b.disabled=!canli||g==1||(b.dataset.a===undefined&&!!is)});
if(!B[4])$('kk').disabled=true;if(!(m&8)||g)$('yk').disabled=true;if(!(m&7)&&!U[10])$('hk').disabled=true;if(g)document.querySelectorAll('#s2 button').forEach(function(b){b.disabled=true});
ayarYaz();ciz()}
function iste(yol){var c=new AbortController(),z=setTimeout(function(){c.abort()},700);return fetch(yol,{signal:c.signal,cache:'no-store'}).then(function(r){clearTimeout(z);return r.json().then(function(j){goster(j);if(r.status==409&&yol[1]=='v'){$('ust').className='';$('du').textContent='Robotu başka bir telefon kullanıyor'}return r.status})}).catch(function(){clearTimeout(z);canli=false;$('ust').className='';$('du').textContent='Robotun WiFi ağına bağlan: MECE309-Robot'})}
setInterval(function(){if(mesgul)return;mesgul=true;iste('/v?i='+i+'&d='+d).then(function(){mesgul=false})},120);
document.querySelectorAll('[data-k]').forEach(function(b){b.onclick=function(){if(b.dataset.sor&&!confirm(b.dataset.sor))return;birak();iste('/k?c='+b.dataset.k).then(function(s){if(s==409)yaz('Robot meşgul, birazdan yeniden dene.')})}});
/* DURDUR: cevap gelene kadar tekrar gönder */
var dt=0;function durdur(){birak();yerel={};dt=20;dene()}
function dene(){if(dt--<=0)return;var c=new AbortController(),z=setTimeout(function(){c.abort()},400);fetch('/d',{signal:c.signal,cache:'no-store'}).then(function(r){clearTimeout(z);dt=0;return r.json()}).then(goster).catch(function(){clearTimeout(z);setTimeout(dene,50)})}
$('dur').addEventListener('pointerdown',function(e){e.preventDefault();durdur()});
/* ölçerek ayarlama */
function oran(id,hedef,enAz,enCok){var v=parseFloat($(id).value.replace(',','.'));if(!(v>=enAz&&v<=enCok)){yaz('Ölçtüğün değeri yaz, '+enAz+' ile '+enCok+' arasında olmalı.');return 0}$(id).value='';return v/hedef}
$('b1').onclick=function(){var k=oran('o1',500,250,1000);if(!k)return;var n=T[5]&2?10:7;ayarla(n,A[n]*k);yaz('Düzeltildi. Bir daha gönder, 500 mm olmalı.')};
$('b2').onclick=function(){var k=oran('o2',360,180,720);if(!k)return;if(T[5]&1)ayarla(9,A[9]*k);else ayarla(8,A[8]/k);yaz('Düzeltildi. Bir daha döndür, tam tur olmalı.')};
$('ceB').onclick=function(){var f=[1,3].concat(Se[5]>=0?[5]:[]).map(function(q){return Math.abs(Se[q]-Se[q+1])}),e=Math.min.apply(0,f);if(!(e>=40))return yaz('Sensörlerden biri bandı görmüyor (en az fark '+e+'). Bandın üstüne getir ya da sensörü yere yaklaştır.');ayarla(2,e/2);yaz('Çizgi eşiği '+Math.round(e/2)+' yapıldı.')};
$('q1').onclick=function(){if(!B[4])return yaz('Kamera kutuyu görmüyor.');ayarla(16,B[4]*5);yaz('Kutu mesafesi ayarlandı.')};
$('q2').onclick=function(){if(!B[12])return yaz('Kamera kartı görmüyor.');ayarla(17,B[12]*10);ayarla(18,B[13]*10);yaz('Kart mesafesi ayarlandı.')};
$('q3').onclick=function(){if(!B[8])return yaz('Kamera engeli görmüyor.');ayarla(14,B[7]+B[9]/2);yaz('Engel sınırı ayarlandı.')};
var tus={};function klavye(){if(basili!==null)return;var k=$('hiz').value/100;i=Math.round(((tus.ArrowUp?1:0)-(tus.ArrowDown?1:0))*100*k);d=Math.round(((tus.ArrowRight?1:0)-(tus.ArrowLeft?1:0))*70*k)}
addEventListener('keydown',function(e){if(e.target.tagName=='INPUT')return;if(e.code=='Space'){e.preventDefault();durdur()}else if(/^Arrow/.test(e.key)&&sekme==0){e.preventDefault();tus[e.key]=1;klavye()}});
addEventListener('keyup',function(e){if(/^Arrow/.test(e.key)){tus[e.key]=0;klavye()}});addEventListener('blur',function(){tus={};birak()});
sec(0);
</script></body></html>)HTML";
