// Telefonda ve bilgisayarda açılan kontrol paneli. Tek ekran: kamera, sürüş, görev,
// sensörler ve günlük; Testler ve Ayarlar sağdan açılan panellerde.
// Ayarların sırası Mega'daki ayarlar.h içindeki AYARLAR tablosuyla aynı olmalı.
#pragma once
const char SAYFA[] PROGMEM = R"HTML(<!doctype html>
<html lang="tr"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover,user-scalable=no">
<meta name="theme-color" content="#e8eae5">
<title>MECE-309 Forklift</title>
<style>
:root{--beton:#e8eae5;--panel:#fbfbf8;--cizgi:#cdd2cb;--murekkep:#1c2321;--soluk:#5b6662;--saha:#1e5a3c;--saha2:#164730;--sari:#f2b705;--kirmizi:#c62b22;--vizor:#1a211f;
--yazi:Bahnschrift,"DIN Alternate","DIN Next","Roboto Condensed","Segoe UI",system-ui,sans-serif;--ust:64px;--alt:0px}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent;-webkit-user-select:none;user-select:none;-webkit-touch-callout:none}
html,body{margin:0;background:var(--beton);color:var(--murekkep);font:15px/1.4 var(--yazi);overscroll-behavior:none}
button{font:600 15px/1.15 var(--yazi);color:var(--murekkep);background:#fff;border:1px solid var(--cizgi);border-radius:6px;min-height:44px;padding:8px 12px;cursor:pointer}
button:hover{border-color:#9aa49f}button:active{background:#dfe4e0}button:disabled{opacity:.38;cursor:default}
button:focus-visible,input:focus-visible{outline:3px solid var(--saha);outline-offset:2px}
.ana{background:var(--saha);border-color:var(--saha);color:#fff;font-size:17px;min-height:52px}.ana:hover{background:var(--saha2)}.ana:active{background:#103823}
.sari{background:var(--sari);border-color:#d9a300}.sari:hover{border-color:#a87e00}.sari:active{background:#d9a300}
button.i{flex:none;min-height:0;width:26px;height:26px;padding:0;border-radius:50%;font:italic 700 14px/1 Georgia,serif;color:var(--saha);border-color:#9fb5a8;background:#fff}
button.i.acik_{background:var(--saha);color:#fff;border-color:var(--saha)}
/* ---------- üst bant ---------- */
#ust{position:sticky;top:0;z-index:20;height:var(--ust);display:flex;align-items:center;gap:18px;padding:0 20px;background:var(--panel);border-bottom:1px solid var(--cizgi)}
.marka{display:flex;align-items:center;gap:10px;flex:none}.marka svg{display:block}
.marka b{font-size:19px;font-weight:700;font-stretch:87.5%;letter-spacing:.01em}
.durum{display:flex;align-items:center;gap:10px;min-width:0;flex:1}
#nokta{flex:none;width:12px;height:12px;border-radius:50%;background:var(--kirmizi);box-shadow:0 0 0 3px #f3d5d2}
#ust.ok #nokta{background:var(--saha);box-shadow:0 0 0 3px #cfe3d7}#ust.is #nokta{background:var(--sari);box-shadow:0 0 0 3px #f8e7b0}
.durum div{min-width:0}.durum b{display:block;font-size:16px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.durum small{display:block;color:var(--soluk);font-size:13px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
#sure{flex:none;font:700 26px/1 var(--yazi);font-variant-numeric:tabular-nums;color:var(--saha);min-width:64px;text-align:right}
#kontrol{display:flex;align-items:center;gap:10px;flex:none}
.ustDgm{display:flex;gap:8px}.ustDgm button{min-width:96px}.ustDgm button[aria-expanded=true]{background:var(--saha);border-color:var(--saha);color:#fff}
.durS{display:flex;align-items:center;gap:6px}
.serit{display:block;padding:5px;border-radius:9px;background:repeating-linear-gradient(-45deg,var(--sari) 0 10px,var(--murekkep) 10px 20px)}
#dur{display:block;width:100%;min-width:176px;min-height:44px;border:0;border-radius:5px;background:var(--kirmizi);color:#fff;font:800 22px/1 var(--yazi);letter-spacing:.06em}
#dur:hover{background:#b0241c}#dur:active{background:#8e1c15}
/* ---------- ana ekran ---------- */
main{padding:16px 20px 12px;max-width:1820px;margin:auto;display:grid;gap:16px;
grid-template-columns:minmax(0,1.55fr) minmax(310px,.9fr) minmax(280px,.85fr);
grid-template-areas:"kam gorev gun" "kam surus gun" "sen surus gun";align-items:start}
#kKam{grid-area:kam}#kGorev{grid-area:gorev}#kSurus{grid-area:surus}#kSen{grid-area:sen}#kGun{grid-area:gun;position:sticky;top:calc(var(--ust) + 16px)}
.kart{background:var(--panel);border:1px solid var(--cizgi);border-radius:8px;padding:14px}
.bas{display:flex;align-items:center;gap:8px;margin:0 0 10px}.bas h2{flex:1;margin:0;font-size:17px;font-weight:700}
p.not{margin:8px 0 0;color:var(--soluk);font-size:13.5px}
/* kamera vizörü */
.vizor{background:var(--vizor);border-color:var(--vizor);color:#e4ebe7}.vizor .bas h2{color:#fff}
.vizor button.i{background:transparent;color:var(--sari);border-color:#5b6a65}.vizor p.not{color:#9fb0aa}
canvas#kam{display:block;width:auto;height:auto;max-width:100%;max-height:max(240px,calc(100vh - var(--ust) - 420px));margin:0 auto;border-radius:4px;background:#121816}
/* görev */
#gorY{margin:0 0 10px;color:var(--soluk)}
.cipler{display:flex;gap:6px;margin:0 0 12px;flex-wrap:wrap}
.cip{border:1px solid var(--cizgi);border-radius:20px;padding:4px 11px;font-size:14px;background:#fff}.cip.var{background:var(--saha);color:#fff;border-color:var(--saha)}
.dgm{display:flex;align-items:center;gap:6px}.dgm>button:first-child{flex:1}
.iki{display:grid;grid-template-columns:1fr 1fr;gap:8px;margin-top:8px}
/* sürüş */
.secim{display:flex;border:1px solid var(--cizgi);border-radius:6px;overflow:hidden;flex:1;background:#fff}
.secim button{flex:1;border:0;border-radius:0;min-height:38px;background:transparent;color:var(--soluk)}
.secim button[aria-pressed=true]{background:var(--murekkep);color:#fff}
#pad{position:relative;width:100%;max-width:240px;aspect-ratio:1;margin:14px auto 6px;border-radius:50%;background:radial-gradient(circle,#fff 0 58%,#f1f3ef 59%);border:1px solid var(--cizgi);touch-action:none;cursor:grab}
#pad:before,#pad:after{content:"";position:absolute;background:var(--cizgi)}#pad:before{left:50%;top:8%;bottom:8%;width:1px}#pad:after{top:50%;left:8%;right:8%;height:1px}
#top{position:absolute;z-index:1;left:50%;top:50%;width:34%;height:34%;margin:-17% 0 0 -17%;border-radius:50%;background:var(--saha);box-shadow:0 3px 0 var(--saha2);pointer-events:none}
#oklar{display:grid;grid-template-columns:repeat(3,72px);grid-template-rows:repeat(3,60px);gap:8px;justify-content:center;margin:14px 0 6px;touch-action:none}
#oklar button{font-size:24px;min-height:0;padding:0}#oklar button.bas_{background:var(--saha);border-color:var(--saha);color:#fff}
.kay{display:flex;gap:10px;align-items:center;margin-top:10px;font-weight:600}
input[type=range]{flex:1;width:100%;accent-color:var(--saha);height:28px;cursor:pointer}
#hizY{min-width:3ch;text-align:right;font-variant-numeric:tabular-nums}
/* sensörler */
.izgara{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:8px}
.kut{border:1px solid var(--cizgi);border-radius:6px;padding:5px 9px 6px;background:#fff;min-width:0}
.kut small{display:block;color:var(--soluk);font-size:12.5px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.kut b{display:block;font-size:19px;font-weight:700;line-height:1.2;font-variant-numeric:tabular-nums;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.kut .alt{display:block;color:var(--soluk);font-size:12px;font-variant-numeric:tabular-nums;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.kut.bant{background:var(--sari);border-color:#d9a300}.kut.bant small,.kut.bant .alt{color:#3d3200}.kut.yok b{color:var(--soluk);font-size:16px}
.olcek{display:block;height:5px;border-radius:3px;background:#e4e8e3;margin-top:5px;overflow:hidden}.olcek i{display:block;height:100%;background:var(--saha)}.kut.bant .olcek i{background:var(--murekkep)}
/* günlük */
#gun{font:13px/1.5 Consolas,ui-monospace,Menlo,monospace;background:var(--vizor);color:#d6e2dd;border-radius:6px;padding:10px 12px;height:calc(100vh - var(--ust) - 110px);min-height:220px;overflow-y:auto;-webkit-user-select:text;user-select:text;white-space:pre-wrap}
#gun .tel{color:#f2cf5b}#gun .sz{color:#7f8f89}
/* çekmeceler */
.cekmece{position:fixed;z-index:15;top:var(--ust);right:0;bottom:var(--alt);width:min(440px,100vw);background:var(--panel);border-left:1px solid var(--cizgi);box-shadow:-12px 0 32px rgba(28,35,33,.16);transform:translateX(105%);visibility:hidden;transition:transform .22s ease,visibility .22s;display:flex;flex-direction:column}
.cekmece.genis{width:min(560px,100vw)}.cekmece.acik{transform:none;visibility:visible}
.cBas{display:flex;align-items:center;gap:10px;padding:14px 16px;border-bottom:1px solid var(--cizgi)}.cBas h2{flex:1;margin:0;font-size:20px}
.cBas button{min-width:44px;font-size:22px;padding:0}
.cIc{flex:1;overflow-y:auto;padding:4px 16px 24px}.cIc>p{color:var(--soluk);margin:12px 0}
.cIc h3{margin:20px 0 6px;font-size:16px;font-weight:700;color:var(--saha);display:flex;align-items:center;gap:8px}
.cIc h3:before{content:"";width:5px;height:16px;border-radius:2px;background:var(--sari)}
.sat{padding:11px 0;border-top:1px solid var(--cizgi)}.grup .sat:first-child,h3+.sat{border-top:0}
.sat .ust_{display:flex;align-items:center;gap:8px}.sat .ust_ b{flex:1;font-weight:600}
.sat small{display:block;color:var(--soluk);font-size:13px;margin-top:2px}
.deg{display:grid;grid-template-columns:44px 1fr 44px;gap:8px;align-items:center;margin-top:8px;text-align:center}
.deg span{font-size:19px;font-weight:700;font-variant-numeric:tabular-nums}.deg button{min-height:40px;padding:0;font-size:22px}
.olc{display:flex;gap:8px;margin-top:8px}.olc input{flex:1;min-width:0;font:inherit;padding:0 10px;min-height:42px;border:1px solid var(--cizgi);border-radius:6px;background:#fff;color:inherit;-webkit-user-select:text;user-select:text}
.ac_{display:flex;border:1px solid var(--cizgi);border-radius:6px;overflow:hidden;margin-top:8px;background:#fff}.ac_ button{flex:1;border:0;border-radius:0;min-height:38px;background:transparent;color:var(--soluk)}.ac_ button[aria-pressed=true]{background:var(--murekkep);color:#fff}
#balon{position:fixed;z-index:30;max-width:320px;cursor:pointer;background:var(--murekkep);color:#fff;font-size:14px;line-height:1.45;padding:10px 12px;border-radius:6px;box-shadow:0 8px 24px rgba(0,0,0,.25);display:none}
#bil{position:fixed;z-index:25;left:50%;transform:translateX(-50%);bottom:calc(var(--alt) + 18px);max-width:min(480px,calc(100vw - 28px));background:var(--murekkep);color:#fff;padding:12px 16px;border-radius:6px;display:none}
.gizli{display:none!important}
/* ---------- orta genişlik ---------- */
@media(max-width:1180px){canvas#kam{width:100%;max-height:none}main{grid-template-columns:minmax(0,1.3fr) minmax(300px,1fr);grid-template-areas:"kam gorev" "kam surus" "sen surus" "gun gun"}#kGun{position:static}#gun{height:300px}
.ustDgm button{min-width:0}#dur{min-width:140px}.marka b{display:none}}
/* ---------- telefon ---------- */
@media(max-width:760px){:root{--ust:58px;--alt:calc(80px + env(safe-area-inset-bottom))}
#ust{gap:10px;padding:0 12px;padding-top:env(safe-area-inset-top);height:calc(var(--ust) + env(safe-area-inset-top))}
.marka b{display:none}#sure{font-size:22px;min-width:0}
#kontrol{position:fixed;left:0;right:0;bottom:0;z-index:20;background:var(--panel);border-top:1px solid var(--cizgi);padding:8px 10px env(safe-area-inset-bottom);display:grid;grid-template-columns:1fr 1.7fr 1fr;gap:8px}
.ustDgm{display:contents}.ustDgm button:first-child{order:1}.durS{order:2}.ustDgm button:last-child{order:3}
.ustDgm button{min-height:60px;min-width:0}.durS{min-width:0}.durS .serit{flex:1}.durS .i{display:none}#dur{min-width:0;min-height:50px;font-size:21px}
main{display:block;padding:12px 12px calc(var(--alt) + 16px)}.kart{margin-bottom:12px}.izgara{grid-template-columns:repeat(3,minmax(0,1fr))}
#gun{height:46vh}.cekmece,.cekmece.genis{left:0;width:auto;border-left:0}}
@media(prefers-reduced-motion:reduce){*{transition:none!important}}
</style></head><body>
<header id="ust">
<div class="marka"><svg width="28" height="28" viewBox="0 0 8 8" aria-hidden="true"><rect width="8" height="8" fill="#1c2321"/><g fill="#fbfbf8"><rect x="1" y="1" width="2" height="1"/><rect x="4" y="1" width="1" height="2"/><rect x="6" y="1" width="1" height="1"/><rect x="1" y="3" width="1" height="2"/><rect x="3" y="4" width="2" height="1"/><rect x="5" y="3" width="2" height="1"/><rect x="2" y="6" width="3" height="1"/><rect x="6" y="5" width="1" height="2"/></g></svg><b>MECE-309 Forklift</b></div>
<div class="durum"><i id="nokta"></i><div><b id="du">Robota bağlanılıyor</b><small id="du2"></small></div></div>
<div id="sure" aria-label="Kalan süre"></div>
<div id="kontrol"><div class="ustDgm"><button data-c="cTest" aria-expanded="false">Testler</button><button data-c="cAyar" aria-expanded="false">Ayarlar</button></div>
<div class="durS"><span class="serit"><button id="dur">DURDUR</button></span><button class="i" data-i="dur" aria-label="Bilgi">i</button></div></div>
</header>

<main>
<section class="kart vizor" id="kKam"><div class="bas"><h2>Kameranın gördüğü</h2><button class="i" data-i="kam" aria-label="Bilgi">i</button></div>
<canvas id="kam" width="640" height="480" aria-label="Kameranın gördüğü nesneler"></canvas><p class="not" id="kamY"></p></section>

<section class="kart" id="kGorev"><div class="bas"><h2>Görev</h2><button class="i" data-i="gorev" aria-label="Bilgi">i</button></div>
<p id="gorY"></p><div class="cipler" id="cip"></div>
<div id="g0"><div class="dgm"><button class="ana" data-k="G" data-sor="Robot alanın A kenarının önünde, sahaya bakıyor mu? Robot kendi başına yürüyecek.">Görevi başlat</button><button class="i" data-i="G" aria-label="Bilgi">i</button></div></div>
<div id="g2" class="gizli"><div class="dgm"><button class="ana" data-k="R" data-sor="Robot kendi başına yürümeye devam edecek. Hazır mı?">Göreve devam et</button><button class="i" data-i="R" aria-label="Bilgi">i</button></div></div>
<div class="iki"><div class="dgm"><button data-k="B" data-sor="Görev bitirilsin mi?">Görevi bitir</button><button class="i" data-i="B" aria-label="Bilgi">i</button></div><div class="dgm"><button data-k="Z" data-sor="Robot şu an başlangıç yerinde mi (A kenarının önü, sahaya bakarak)?">Konumu sıfırla</button><button class="i" data-i="Z" aria-label="Bilgi">i</button></div></div>
<div class="iki"><div class="dgm"><button data-k="T" id="tas">Çatal boş</button><button class="i" data-i="T" aria-label="Bilgi">i</button></div><div class="dgm"><button data-k="N">Bırakılan +1</button><button class="i" data-i="N" aria-label="Bilgi">i</button></div></div>
</section>

<section class="kart" id="kSurus"><div class="bas"><h2>Sürüş</h2><button class="i" data-i="surus" aria-label="Bilgi">i</button></div>
<div class="dgm"><div class="secim" id="mod"><button data-m="0" aria-pressed="true">Joystick</button><button data-m="1" aria-pressed="false">Ok tuşları</button></div><button class="i" data-i="mod" aria-label="Bilgi">i</button></div>
<div id="pad"><div id="top"></div></div>
<div id="oklar" class="gizli"><span></span><button data-o="i" aria-label="İleri">&#9650;</button><span></span><button data-o="s" aria-label="Sola">&#9664;</button><span></span><button data-o="r" aria-label="Sağa">&#9654;</button><span></span><button data-o="g" aria-label="Geri">&#9660;</button><span></span></div>
<div class="kay"><span>Hız</span><input id="hiz" type="range" min="30" max="100" value="70" aria-label="Elle sürüş hızı"><span id="hizY">70</span><button class="i" data-i="hiz" aria-label="Bilgi">i</button></div>
<div class="iki"><div class="dgm"><button class="sari" data-k="Y">Çatalı kaldır</button><button class="i" data-i="Y" aria-label="Bilgi">i</button></div><div class="dgm"><button class="sari" data-k="A">Çatalı indir</button><button class="i" data-i="A" aria-label="Bilgi">i</button></div></div>
</section>

<section class="kart" id="kSen"><div class="bas"><h2>Sensörler</h2><button class="i" data-i="sensor" aria-label="Bilgi">i</button></div>
<div class="izgara" id="sen"></div></section>

<section class="kart" id="kGun"><div class="bas"><h2>Günlük</h2><button class="i" data-i="gunluk" aria-label="Bilgi">i</button><button id="gunT">Temizle</button></div>
<div id="gun" aria-live="polite"></div></section>
</main>

<aside class="cekmece" id="cTest" aria-label="Testler"><div class="cBas"><h2>Testler</h2><button class="kapat" aria-label="Kapat">&times;</button></div>
<div class="cIc test"><p>Robotun parçalarını dener ve ölçerek ayarlar. Bilgisayarda bu panel açıkken kamera ve sensörler solda görünmeye devam eder.</p>
<h3>Hareket testleri</h3>
<div class="sat"><div class="ust_"><b>Motorlar</b><button class="i" data-i="E" aria-label="Bilgi">i</button><button data-k="E" data-sor="Tekerler havada mı?">Başlat</button></div><small>Tekerler havadayken: sol ileri, sol geri, sağ ileri, sağ geri</small></div>
<div class="sat"><div class="ust_"><b>Düz gitme (500 mm)</b><button class="i" data-i="F" aria-label="Bilgi">i</button><button data-k="F" data-sor="Robotun önünde 1 m boşluk var mı?">Başlat</button></div><small>Gittiği mesafeyi ölçüp yaz</small>
<div class="olc"><input id="o1" inputmode="numeric" placeholder="Ölçtüğün mm"><button id="b1">Düzelt</button></div></div>
<div class="sat"><div class="ust_"><b>Dönüş (tam tur)</b><button class="i" data-i="O" aria-label="Bilgi">i</button><button data-k="O" data-sor="Robotun çevresi boş mu?">Başlat</button></div><small>Kaç derece döndüğünü yaz</small>
<div class="olc"><input id="o2" inputmode="numeric" placeholder="Döndüğü derece"><button id="b2">Düzelt</button></div></div>
<div class="sat"><div class="ust_"><b>Tarama</b><button class="i" data-i="Q" aria-label="Bilgi">i</button><button data-k="Q" data-sor="Robotun çevresi boş mu?">Başlat</button></div><small>Yavaşça döner, kutu görünce durur</small></div>
<div class="sat"><div class="ust_"><b>Kutuyu takip et</b><button class="i" data-i="P" aria-label="Bilgi">i</button><button data-k="P" data-sor="Kutu robotun 1 m kadar önünde mi?">Başlat</button></div><small>Kutuya döner ve yaklaşır, çatalı kullanmaz</small></div>
<div class="sat"><div class="ust_"><b>Kutuyu al</b><button class="i" data-i="K" aria-label="Bilgi">i</button><button data-k="K" data-sor="Kutu robotun hemen önünde mi?">Başlat</button></div><small>Çaprazsa karşısına geçer, hizalanır, çatalı sokar, kaldırır</small></div>
<h3>Ölçerek ayarlama</h3>
<div class="sat"><div class="ust_"><b>Çizgi eşiği</b><button class="i" data-i="ce" aria-label="Bilgi">i</button><button id="ceB">Ayarla</button></div><small id="ceY">Sensörleri bandın üstüne getir</small></div>
<div class="sat"><div class="ust_"><b>Kutu mesafesi</b><button class="i" data-i="q1" aria-label="Bilgi">i</button><button id="q1">Ayarla</button></div><small>Kutu kameranın tam 50 cm önünde</small></div>
<div class="sat"><div class="ust_"><b>Çatalın ortası</b><button class="i" data-i="q2" aria-label="Bilgi">i</button><button id="q2">Ayarla</button></div><small>Kutu çatalın tam önünde, ortalı</small></div>
<div class="sat"><div class="ust_"><b>Düz duran etiket</b><button class="i" data-i="q3" aria-label="Bilgi">i</button><button id="q3">Ayarla</button></div><small>Kutunun etiketli yüzü kameraya tam bakıyor</small></div>
</div></aside>

<aside class="cekmece genis" id="cAyar" aria-label="Ayarlar"><div class="cBas"><h2>Ayarlar</h2><button class="kapat" aria-label="Kapat">&times;</button></div>
<div class="cIc"><p id="ayK">Değiştirdiğin değer anında robota geçer ve robotun hafızasında kalır.</p><div id="ay"></div>
<h3>Varsayılana dön</h3><div class="sat"><div class="ust_"><b>Bütün ayarlar</b><button class="i" data-i="X" aria-label="Bilgi">i</button><button data-k="X" data-sor="Bütün ayarlar ayarlar.h'deki değerlere dönsün mü?">Varsayılana döndür</button></div></div>
</div></aside>

<div id="balon" role="tooltip"></div><div id="bil" role="status"></div>
<script>
var $=function(i){return document.getElementById(i)},ileri=0,donus=0,mesgul=false,T=[],S=[],B=[],A=[],J={},canli=false,yerel={},gunluk={};
var AD=['Bekliyor','Kutu arıyor','Kutuya gidiyor','Kutuyu alıyor','Alana gidiyor','Kutuyu bırakıyor','Görev bitti'];
var BILGI={
kam:"HuskyLens Arduino'ya görüntü göndermez; yalnız gördüğü nesnelerin numarasını, yerini ve boyunu gönderir. Burada o nesneler kameradaki yerlerinde çerçeve olarak çizilir. Yanındaki cm, kameraya tahmini uzaklık: Testler'deki \"Kutu mesafesi\" ayarlandıysa doğrudur. Sarı kesikli çizgi çatalın ortası.",
surus:"Robotu elle sürmek için. Bırakınca robot durur. Görev sürerken sürmeye başlarsan görev duraklar ve kontrol sana geçer. Bilgisayarda W A S D ya da ok tuşları da sürer (W ileri, S geri, A sola, D sağa), boşluk tuşu DURDUR'dur.",
mod:"Joystick: daireye bas, gitmek istediğin yöne kaydır. Ok tuşları: basılı tuttuğun sürece o yöne gider; bilgisayarda klavyedeki W A S D ya da ok tuşlarıyla da sürersin, ekrandaki tuşlar da yanar.",
hiz:"Elle sürüşte en yüksek hız. Görevdeki hızlar Ayarlar'da.",
Y:"Çatalı üst açıya kaldırır (Ayarlar → Çatalın üst açısı).",A:"Çatalı alt açıya indirir (Ayarlar → Çatalın alt açısı).",
sensor:"Çizgi: \"Bant\" görünce kutu sarıya döner; küçük yazı sensörün okuması ve açılışta ölçülen zemin değeri. Robotu açarken çizgi sensörleri bandın üstünde olmamalı. Ultrasonik: önündeki cismin uzaklığı, çubuk 1 m'den yakınlaştıkça dolar (\"boş\": 1 m içinde bir şey yok). Enkoder: teker dönünce artan sayaç. Yön: robotun açısı (sola dönünce artar). Konum: görev başlangıcına göre robotun yeri.",
gorev:"Robot üç kutuyu bulup alır ve bırakma alanına bırakır. Alanın yerini görev başladığı noktaya göre bilir.",
G:"Robotu alanın A kenarının önüne, sahaya bakacak şekilde koy ve bas (uzaklık: Ayarlar → Başlangıç mesafesi). Robot kendi başına çalışır, 10 dakika saymaya başlar.",
R:"DURDUR'dan sonra göreve kaldığı yerden devam eder: çatalda kutu varsa alana, yoksa kutu aramaya gider. Robotu elle sürdüysen konumunu takip etmeye devam etmiştir.",
B:"Görevi bitirir. Robot bekler, kontrol sende kalır.",
Z:"Robotu elle başlangıç yerine (A kenarının önü, sahaya bakarak) koyduysan bas: robot konumunu sıfırlar ve alanın yerini yeniden bilir.",
T:"Çatalda kutu var mı bilgisini düzeltir. Kutuyu elle çatala koyduysan ya da çataldan aldıysan kullan.",
N:"Alana elle bir kutu koyduysan bırakılan kutu sayısını bir artırır.",
dur:"Robotu hemen durdurur. Görev sürüyorsa duraklar ve kontrol sana geçer; devam etmek için \"Göreve devam et\". Bilgisayarda boşluk tuşu.",
E:"Tekerler havadayken bas. Sırayla sol ileri, sol geri, sağ ileri, sağ geri döner. \"İleri\"de geri dönen teker için Ayarlar'da o motorun yönünü Ters yap.",
F:"Robot 500 mm düz gider. Gittiği mesafeyi metreyle ölçüp kutuya yaz, Düzelt'e bas: teker çapı düzelir. Sonra bir daha dene.",
O:"Robot sola tam tur döner. Kaç derece döndüğünü yaz, Düzelt'e bas: jiroskop çarpanı (jiroskop yoksa tekerler arası) düzelir.",
Q:"Robot yavaşça döner, kamerada kutu görünce durur. Kutuyu görmeden geçip gidiyorsa Ayarlar → Tarama hızını azalt.",
P:"Kutuyu 1 m kadar önüne koy. Robot kutuya döner ve son yaklaşma mesafesine kadar gelir. Uzaklık ve yön Günlük'te yazar.",
K:"Kutuyu robotun hemen önüne koy (ya da takip testinden sonra bas). Robot kutu çaprazsa karşısına geçer, hizalanır, çatalı sokar, kaldırır ve alıp almadığını Günlük'e yazar.",
ce:"Ön ve arka çizgi sensörlerini bandın üstüne getir, bas. Eşik, bant ile zemin arasındaki farkın yarısı olur. Robot açılırken sensörler zeminde olmalıydı.",
q1:"Kutuyu kameranın tam 50 cm önüne, etiketli yüzü kameraya bakacak şekilde koy, bas. Robot kutuya uzaklığı buna göre hesaplar.",
q2:"Kutuyu alınacakmış gibi çatalın tam önüne, ortalı koy, bas. Robot çatalı sokmadan önce etiketi görüntüde bu yere getirir.",
q3:"Kutuyu etiketli yüzü kameraya tam bakacak şekilde 30-40 cm önüne koy, bas. Robot kutunun çapraz durduğunu buna göre anlar.",
X:"Bütün ayarları ayarlar.h'deki değerlere döndürür. Telefondan yaptığın ayarlar silinir.",
gunluk:"Robotun ne yaptığını ve neden yaptığını yazar. Sarı satırlar senin gönderdiğin komutlar. Bir sorun olunca buraya bak, ekran görüntüsünü at."};
/* ayarlar: [sıra, ad, açıklama, birim, bölen, adım, en az, en çok, seçenekler] (sıra ayarlar.h ile aynı) */
var AY=[['Çatal'],
[0,'Çatalın alt açısı','Çatal aşağıdayken servonun açısı. Çatal yerden ~5 mm yukarıda olmalı ki kutunun altına girsin. Değiştirince çatal hemen oraya gider.','°',1,1,0,180],
[1,'Çatalın üst açısı','Çatal yukarıdayken servonun açısı. Kutu yerden 1-2 cm kalkmalı. Değiştirince çatal hemen oraya gider.','°',1,1,0,180],
[2,'Çatalı sokma yolu','Robot kutunun önünde hizalandıktan sonra çatalı kutunun altına sokmak için düz ilerlediği yol. Çatal yarım giriyorsa artır, kutuyu itiyorsa azalt.','mm',1,5,0,400],
[3,'Kutu oturdu anahtarı','Çatalın arkasında, kutu tam oturunca basılan bir anahtar takılıysa (D4 ve GND) Var yap. O zaman robot çatalı anahtar basılınca kaldırır.','',1,1,0,1,['Yok','Var']],
['Motorlar ve hızlar'],
[4,'Sol motor yönü','Motor testinde "Sol ileri" yazarken sol teker geriye dönüyorsa Ters yap.','',1,1,0,1,['Normal','Ters']],
[5,'Sağ motor yönü','Motor testinde "Sağ ileri" yazarken sağ teker geriye dönüyorsa Ters yap.','',1,1,0,1,['Normal','Ters']],
[6,'Sağ motor gücü','Robot düz gitmiyorsa: sola kayıyorsa azalt, sağa kayıyorsa artır.','%',1,1,70,130],
[7,'En düşük güç','Tekerin dönmeye başladığı güç (0-255). Teker yavaş komutlarda kalkmıyorsa artır.','',1,5,40,200],
[8,'Sürüş hızı','Görevde normal ilerleme hızı.','%',1,5,20,100],
[9,'Yaklaşma hızı','Kutuya ve alana yaklaşırken hız.','%',1,5,15,100],
[10,'Dönüş hızı','Yerinde dönme hızı.','%',1,5,20,100],
[11,'Tarama hızı','Kutu ararken yavaş dönme hızı. Robot kutuyu görmeden geçip gidiyorsa azalt.','%',1,5,10,100],
['Robotun ölçüleri'],
[12,'Teker çapı','Testler\'deki düz gitme testiyle düzeltilir.','mm',10,1,400,1000],
[13,'Tekerler arası','İki tekerin yere değdiği noktalar arası. Jiroskop yoksa dönüş testiyle düzeltilir.','mm',10,5,800,3000],
[14,'Çizgi sensörlerinin yeri','Teker ekseninden ön çizgi sensörlerine uzaklık. Cetvelle ölç.','mm',1,1,0,300],
[15,'Kutunun yeri','Kutu çatala tam oturunca kutunun ortası teker ekseninin ne kadar önünde. Cetvelle ölç.','mm',1,5,50,400],
[16,'Kameranın yeri','Teker ekseninden kameraya uzaklık (kamera eksenin önündeyse artı).','mm',1,5,-100,300],
[17,'Jiroskop çarpanı','Testler\'deki dönüş testiyle düzeltilir.','',1000,1,800,1200],
[18,'Jiroskop yönü','Robot sola dönünce Sensörler\'deki yön azalıyorsa Ters yap.','',1,1,0,1,['Normal','Ters']],
['Sensörler'],
[19,'Çizgi eşiği','Çizgi sensörünün okuması zeminden bu kadar farklıysa bant sayılır. Testler\'deki "Çizgi eşiği" ile bulunur.','',1,10,20,600],
[20,'Engel mesafesi','Ön ultrasoniklerden biri bundan yakın ölçerse robot engel var sayar.','cm',1,1,8,80],
['Kamera'],
[21,'Kamera modu','Etiket: HuskyLens Tag Recognition (kutular, kolon ve engel etiketli). Renk: Color Recognition (kutular ve engel renginden).','',1,1,0,1,['Etiket','Renk']],
[22,'Kutu A\'nın ID\'si','HuskyLens\'te Kutu 1\'in etiketine verilen numara. Renk modunda kutunun renginin numarası.','',1,1,0,20],
[23,'Kutu B\'nin ID\'si','Kutu 2\'nin etiketi. Renk modunda 0.','',1,1,0,20],
[24,'Kutu C\'nin ID\'si','Kutu 3\'ün etiketi. Renk modunda 0.','',1,1,0,20],
[25,'Kolon D\'nin ID\'si','Kolonun A kenarına bakan yüzündeki etiket. Yoksa 0.','',1,1,0,20],
[26,'Kolon E\'nin ID\'si','Kolonun B kenarına bakan yüzündeki etiket. Yoksa 0.','',1,1,0,20],
[27,'Engelin ID\'si','Engelin etiketi. Renk modunda engelin renginin numarası.','',1,1,0,20],
[28,'Mesafe sabiti','Kameranın kutuya uzaklığı bundan hesaplanır. Testler\'deki "Kutu mesafesi" ile bulunur.','',1,5,20,2000],
[29,'Çatalın ortası','Kutu çatalın tam önündeyken etiketin görüntüdeki yatay yeri. Testler\'deki "Çatalın ortası" ile bulunur.','px',1,1,60,260],
[30,'Düz duran etiketin oranı','Kutu tam karşıdayken etiketin boyu/eni. Testler\'deki "Düz duran etiket" ile bulunur.','',1000,10,500,1300],
[31,'Çapraz sınırı','Kutu bundan çok dönükse robot önce kutunun karşısına geçer.','°',1,1,3,45],
[32,'Son yaklaşma mesafesi','Kamera kutuya bu kadar yaklaşınca robot durur, hizalanır ve çatalı sokar.','mm',1,10,150,800],
['Saha ve bırakma alanı'],
[33,'Başlangıç mesafesi','Görev başında robotun teker ekseni ile alanın A kenarındaki bant arası. Robotu her denemede aynı yere koy.','mm',1,10,0,1500],
[34,'Alanın derinliği','Bırakma alanının A kenarından içeri derinliği. Okulda ölç.','mm',1,10,300,1500],
[35,'Alanın genişliği','Bırakma alanının A kenarı boyunca genişliği. Okulda ölç.','mm',1,10,300,1500],
[36,'Kolon nerede','Görev başında robot sahaya bakarken kolon ve saha robotun solunda mı sağında mı?','',1,1,0,1,['Solda','Sağda']],
[37,'Kolonun eni','Kolonun bir yüzünün eni. Robot kolon etiketini görünce konumunu buna göre düzeltir.','mm',1,10,50,1000],
[38,'Bırakma kayması','Kutular alanın ortasından kolonun ters tarafına bu kadar kayık bırakılır, robot kolona çarpmasın.','mm',1,10,0,500]];
function yaz(m){var b=$('bil');b.textContent=m;b.style.display='block';clearTimeout(b.z);b.z=setTimeout(function(){b.style.display='none'},4500)}
function saat(){var d=new Date();return('0'+d.getHours()).slice(-2)+':'+('0'+d.getMinutes()).slice(-2)+':'+('0'+d.getSeconds()).slice(-2)}
function telGunluk(m){var t=Date.now();gunluk['t'+t+Math.random()]={n:t,s:saat(),m:m,tel:1};gunCiz()}
/* bilgi balonu */
var balon=$('balon'),balonSahibi=null;
function balonAc(b){if(balonSahibi&&balonSahibi!==b)balonSahibi.classList.remove('acik_');b.classList.add('acik_');var r=b.getBoundingClientRect();balon.textContent=BILGI[b.dataset.i]||b.dataset.t||'';balon.style.display='block';var w=balon.offsetWidth,h=balon.offsetHeight,x=Math.min(Math.max(8,r.right-w),innerWidth-w-8),y=r.top-h-8;if(y<8)y=r.bottom+8;balon.style.left=x+'px';balon.style.top=y+'px';balonSahibi=b}
function balonKapat(){if(balonSahibi)balonSahibi.classList.remove('acik_');balon.style.display='none';balonSahibi=null}
/* bas-çek: i'ye basınca açılır, aynı i'ye ya da balona basınca kapanır */
document.addEventListener('click',function(e){var b=e.target.closest&&e.target.closest('button.i');if(b){e.stopPropagation();e.preventDefault();if(balonSahibi===b)balonKapat();else balonAc(b);return}if(balon.contains(e.target))balonKapat()},true);
function balonIzle(){if(!balonSahibi)return;var r=balonSahibi.getBoundingClientRect();if(!r.width){balonKapat();return}balonAc(balonSahibi)}
document.addEventListener('scroll',balonIzle,true);addEventListener('resize',balonIzle);
/* çekmeceler */
function cekmece(id){document.querySelectorAll('.cekmece').forEach(function(c){var ac=c.id===id&&!c.classList.contains('acik');c.classList.toggle('acik',ac)});
document.querySelectorAll('[data-c]').forEach(function(b){b.setAttribute('aria-expanded',$(b.dataset.c).classList.contains('acik'))});balonKapat()}
document.querySelectorAll('[data-c]').forEach(function(b){b.onclick=function(){cekmece(b.dataset.c)}});
document.querySelectorAll('.kapat').forEach(function(b){b.onclick=function(){cekmece(null)}});
/* ayar listesi */
var AYH='';AY.forEach(function(a){if(a.length==1){AYH+=(AYH?'</div>':'')+'<h3>'+a[0]+'</h3><div class="grup">';return}
AYH+='<div class="sat"><div class="ust_"><b>'+a[1]+'</b><button class="i" data-t="'+a[2].replace(/"/g,'&quot;')+'" aria-label="Bilgi">i</button></div>'+
(a[8]?'<div class="ac_">'+a[8].map(function(s,k){return'<button data-a="'+a[0]+'" data-v="'+k+'" aria-pressed="false">'+s+'</button>'}).join('')+'</div>':
'<div class="deg"><button data-a="'+a[0]+'" data-y="-'+a[5]+'" aria-label="Azalt">−</button><span id="v'+a[0]+'">?</span><button data-a="'+a[0]+'" data-y="'+a[5]+'" aria-label="Artır">+</button></div><input type="range" id="r'+a[0]+'" data-a="'+a[0]+'" min="'+a[6]+'" max="'+a[7]+'" step="'+a[5]+'" aria-label="'+a[1]+'">')+'</div>'});
$('ay').innerHTML=AYH+'</div>';
function deger(a,v){if(v===undefined)return'?';var d=a[4],s=d>1?(v/d).toFixed(d>=1000?3:1):String(v);return s+(a[3]=='°'||a[3]=='%'?a[3]:a[3]?' '+a[3]:'')}
function ayarYaz(){AY.forEach(function(a){if(a.length==1)return;var n=a[0],v=yerel[n]?yerel[n].v:A[n];if(a[8]){document.querySelectorAll('[data-a="'+n+'"][data-v]').forEach(function(b){b.setAttribute('aria-pressed',v==+b.dataset.v)});return}$('v'+n).textContent=deger(a,v);var r=$('r'+n);if(v!==undefined&&document.activeElement!==r)r.value=v})}
function ayarla(n,v){if(isNaN(v))return;var a=AY.filter(function(x){return x[0]===n})[0];if(a)v=Math.min(a[7],Math.max(a[6],v));yerel[n]={v:Math.round(v),t:Date.now(),g:0};ayarYaz()}
document.querySelectorAll('[data-a][data-y]').forEach(function(b){b.onclick=function(){var n=+b.dataset.a,v=yerel[n]?yerel[n].v:A[n];if(v===undefined)return yaz('Önce robota bağlan.');ayarla(n,v+ +b.dataset.y)}});
document.querySelectorAll('[data-a][data-v]').forEach(function(b){b.onclick=function(){if(A[+b.dataset.a]===undefined)return yaz('Önce robota bağlan.');ayarla(+b.dataset.a,+b.dataset.v)}});
document.querySelectorAll('input[type=range][data-a]').forEach(function(r){r.oninput=function(){if(A[+r.dataset.a]===undefined)return;ayarla(+r.dataset.a,+r.value)};r.onchange=function(){r.blur()}});
setInterval(function(){var su=Date.now();for(var n in yerel){var y=yerel[n];if(A[n]==y.v&&(y.g||su-y.t>400)){delete yerel[n];continue}
if(y.g&&su-y.g>9000){delete yerel[n];ayarYaz();yaz('Ayar robota ulaşmadı. Görev sürüyorsa önce DURDUR.');continue}
if(!y.g&&su-y.t>400&&!J.bekliyor&&canli&&T[9]!=1&&!(T[5]&16)){y.g=su;iste('/a?n='+n+'&v='+y.v).then(function(s){if(s!=200)y.g=0});return}}},150);
/* sürüş */
var pad=$('pad'),tp=$('top'),basili=null,ok={};
function k(){return $('hiz').value/100}
$('hiz').oninput=function(){$('hizY').textContent=this.value};
function tut(e){var r=pad.getBoundingClientRect(),x=(e.clientX-r.left)/r.width*2-1,y=(e.clientY-r.top)/r.height*2-1,m=Math.hypot(x,y);if(m>1){x/=m;y/=m}
tp.style.left=50+x*33+'%';tp.style.top=50+y*33+'%';if(Math.abs(y)<.12)y=0;if(Math.abs(x)<.15)x=0;ileri=Math.round(-y*100*k());donus=Math.round(x*70*k())}
function birak(){basili=null;ileri=donus=0;ok={};tp.style.left=tp.style.top='50%';document.querySelectorAll('#oklar button').forEach(function(b){b.classList.remove('bas_')})}
pad.addEventListener('pointerdown',function(e){basili=e.pointerId;pad.setPointerCapture(e.pointerId);tut(e)});
pad.addEventListener('pointermove',function(e){if(basili===e.pointerId)tut(e)});
['pointerup','pointercancel','lostpointercapture'].forEach(function(n){pad.addEventListener(n,birak)});
function okHesap(){ileri=Math.round(((ok.i?1:0)-(ok.g?1:0))*100*k());donus=Math.round(((ok.r?1:0)-(ok.s?1:0))*70*k())}
document.querySelectorAll('#oklar button').forEach(function(b){var o=b.dataset.o;
b.addEventListener('pointerdown',function(e){e.preventDefault();b.setPointerCapture(e.pointerId);ok[o]=1;b.classList.add('bas_');okHesap()});
['pointerup','pointercancel','lostpointercapture'].forEach(function(n){b.addEventListener(n,function(){ok[o]=0;b.classList.remove('bas_');okHesap()})})});
document.querySelectorAll('#mod button').forEach(function(b){b.onclick=function(){var m=b.dataset.m;document.querySelectorAll('#mod button').forEach(function(c){c.setAttribute('aria-pressed',c===b)});$('pad').className=m=='0'?'':'gizli';$('oklar').className=m=='1'?'':'gizli';birak()}});
document.addEventListener('visibilitychange',function(){if(document.hidden)birak()});
/* klavye: W A S D ya da ok tuşları sürer, boşluk DURDUR, Esc kapatır */
var TUS={KeyW:'i',ArrowUp:'i',KeyS:'g',ArrowDown:'g',KeyA:'s',ArrowLeft:'s',KeyD:'r',ArrowRight:'r'};
function okIsik(o,v){var b=document.querySelector('#oklar [data-o="'+o+'"]');if(b)b.classList.toggle('bas_',!!v)}
addEventListener('keydown',function(e){if(e.target.tagName=='INPUT')return;if(e.code=='Space'){e.preventDefault();durdur();return}if(e.key=='Escape'){if(balonSahibi)balonKapat();else cekmece(null);return}
var o=TUS[e.code];if(!o||e.ctrlKey||e.metaKey||e.altKey)return;e.preventDefault();if(e.repeat||basili!==null)return;ok[o]=1;okIsik(o,1);okHesap()});
addEventListener('keyup',function(e){var o=TUS[e.code];if(!o)return;ok[o]=0;okIsik(o,0);if(basili===null)okHesap()});addEventListener('blur',birak);
/* kamera vizörü */
function ad(id){var r=A[21]==1;if(id==A[22])return r?'Kutu':'Kutu A';if(!r&&id==A[23])return'Kutu B';if(!r&&id==A[24])return'Kutu C';if(!r&&id==A[25])return'Kolon D';if(!r&&id==A[26])return'Kolon E';if(id==A[27])return r?'Engel':'Engel F';return'ID '+id}
function renk(id){if(id==A[22]||id==A[23]||id==A[24])return'#ff5a4b';if(id==A[25]||id==A[26])return'#46c98a';if(id==A[27])return'#f2b705';return'#a5b1ad'}
function boy(id){return id==A[25]||id==A[26]?150:id==A[27]?70:60}
function kamera(){var c=$('kam'),g=c.getContext('2d'),n=0,x,y;g.fillStyle='#121816';g.fillRect(0,0,640,480);g.strokeStyle='#212b28';g.lineWidth=1;
for(x=80;x<640;x+=80){g.beginPath();g.moveTo(x,0);g.lineTo(x,480);g.stroke()}for(y=80;y<480;y+=80){g.beginPath();g.moveTo(0,y);g.lineTo(640,y);g.stroke()}
g.strokeStyle='#5f6e69';g.lineWidth=3;[[0,0,1,1],[640,0,-1,1],[0,480,1,-1],[640,480,-1,-1]].forEach(function(q){g.beginPath();g.moveTo(q[0]+q[2]*34,q[1]+q[3]*10);g.lineTo(q[0]+q[2]*10,q[1]+q[3]*10);g.lineTo(q[0]+q[2]*10,q[1]+q[3]*34);g.stroke()});
if(A[29]){g.setLineDash([12,10]);g.strokeStyle='#f2b705';g.lineWidth=2;g.beginPath();g.moveTo(A[29]*2,0);g.lineTo(A[29]*2,480);g.stroke();g.setLineDash([])}
var sayi=B[1]||0,dolu=[];if(canli&&(T[5]&8))for(var i=0;i<sayi;i++){var o=B.slice(2+i*5,7+i*5);if(o.length<5)break;n++;var r=renk(o[0]),sol=(o[1]-o[3]/2)*2,ust=(o[2]-o[4]/2)*2;
g.strokeStyle=r;g.lineWidth=5;g.strokeRect(sol,ust,o[3]*2,o[4]*2);
var cm=A[28]&&o[3]?Math.round(A[28]*100*(boy(o[0])/60)/o[3]/10):0,yazi=ad(o[0])+(cm?'  ~'+cm+' cm':'');g.font='700 21px Bahnschrift,"DIN Alternate",system-ui,sans-serif';var tw=g.measureText(yazi).width,alt_=ust+o[4]*2+26;x=Math.min(Math.max(6,sol),634-tw);y=ust-12;
var carp=function(){return dolu.some(function(q){return x<q[0]+q[2]+8&&q[0]<x+tw+8&&Math.abs(q[1]-y)<28})};for(var t=0;t<6&&(y<26||carp());t++)y=y<26?alt_:y-28;if(y<26)y=alt_;dolu.push([x,y,tw]);
g.fillStyle='rgba(18,24,22,.85)';g.fillRect(x-5,y-21,tw+10,28);g.fillStyle=r;g.fillText(yazi,x,y)}
if(!canli||!(T[5]&8)){g.fillStyle='#7f8f89';g.font='600 24px Bahnschrift,system-ui,sans-serif';g.textAlign='center';g.fillText(!canli?'Robot bağlı değil':'Kamera cevap vermiyor',320,248);g.textAlign='left'}
$('kamY').textContent=!canli?'':!(T[5]&8)?'HuskyLens I2C modunda mı, kabloları takılı mı?':n?'':'Öğretilen hiçbir nesne görünmüyor. Kamera modu ve ID\'ler Ayarlar\'da.'}
/* sensörler */
function kutu(ad_,deg,alt,cls,olcek){return'<div class="kut'+(cls?' '+cls:'')+'"><small>'+ad_+'</small><b>'+deg+'</b>'+(alt?'<span class="alt">'+alt+'</span>':'')+(olcek!==undefined?'<span class="olcek"><i style="width:'+olcek+'%"></i></span>':'')+'</div>'}
function sensor(){var es=A[19]||150,h=[];
function cz(ad_,q){var v=S[q],z=S[q+1];if(v===undefined)return kutu(ad_,'?');if(v<0)return kutu(ad_,'takılı değil','','yok');var b=Math.abs(v-z)>es;return kutu(ad_,b?'Bant':'Zemin',v+' / zemin '+z,b?'bant':'')}
function us(ad_,v){if(v===undefined)return kutu(ad_,'?');var bos=v>=999||v<=0;return kutu(ad_,bos?'boş':v+' cm','',!bos&&v<(A[20]||25)?'bant':'',bos?0:Math.max(4,100-Math.min(v,100)))}
h.push(cz('Sol çizgi',1),cz('Sağ çizgi',3),cz('Arka çizgi',5),us('Sol ultrasonik',S[7]),us('Sağ ultrasonik',S[8]),us('Arka ultrasonik',S[9]),
kutu('Sol enkoder',S[10]===undefined?'?':S[10]),kutu('Sağ enkoder',S[11]===undefined?'?':S[11]),
kutu('Yön',T[4]===undefined?'?':T[4]+'°',T[5]===undefined?'':T[5]&1?'jiroskop':'jiroskop yok, tekerlerden'),
kutu('Konum',T[2]===undefined?'?':Math.round(T[2]/10)+', '+Math.round(T[3]/10)+' cm','x, y başlangıca göre'),
kutu('Çatal',T[11]===undefined?'?':T[11]+'°',T[8]?'kutu var':'boş'),
kutu('Kutu oturdu',T[12]===undefined?'?':A[3]?(T[12]?'basılı':'basılı değil'):'anahtar yok','',A[3]?(T[12]?'bant':''):'yok'));
$('sen').innerHTML=h.join('')}
/* günlük */
function gunCiz(){var d=$('gun'),alt=d.scrollTop+d.clientHeight>=d.scrollHeight-24,l=Object.keys(gunluk).map(function(k){return gunluk[k]}).sort(function(a,b){return a.n-b.n}).slice(-250);
d.innerHTML=l.map(function(x){return'<div'+(x.tel?' class="tel"':'')+'><span class="sz">'+x.s+'</span>  '+x.m.replace(/&/g,'&amp;').replace(/</g,'&lt;')+'</div>'}).join('');if(alt)d.scrollTop=d.scrollHeight}
$('gunT').onclick=function(){gunluk={};gunCiz()};
/* durum */
function sayi(s){return(s||'').split(',').map(Number)}
function goster(j){J=j;T=j.t?sayi(j.t):[];S=j.s?sayi(j.s):[];B=j.b?sayi(j.b):[];(j.a||[]).forEach(function(s){var v=sayi(s);for(var n=2;n<v.length;n++)A[v[1]+n-2]=v[n]});
var yeni=false,simdi=Date.now();(j.g||[]).forEach(function(s,q){var c=s.indexOf(','),key='r'+s;if(!gunluk[key]){gunluk[key]={n:simdi+q/100,s:saat(),m:s.slice(c+1)};yeni=true}});if(yeni)gunCiz();
canli=j.yas<1500&&T.length>13;var g=canli?T[9]:0,is=j.bekliyor||T[5]&16;
$('ust').className=!canli?'':is||g==1?'is':'ok';
$('du').textContent=!canli?'Robot cevap vermiyor':g==1?AD[T[1]]:g==2?'Duraklatıldı, kontrol sende':is?'Komut uygulanıyor':T[1]==6?'Görev bitti':'Hazır, kontrol sende';
$('du2').textContent=!canli?'Robotun pili açık mı, bu cihaz MECE309-Robot ağında mı?':(T[6]||0)+' kutu alanda, '+(T[8]?'çatalda kutu var':'çatal boş');
var kal=T[13];$('sure').textContent=canli&&g?Math.floor(kal/60)+':'+('0'+kal%60).slice(-2):'';
$('g0').className=g?'gizli':'';$('g2').className=g==2?'':'gizli';
$('gorY').textContent=!canli?'Robot bağlı değil.':g==1?AD[T[1]]+'. DURDUR ya da sürüş görevi duraklatır.':g==2?'Robotu sürebilirsin. Devam edince kaldığı yerden sürer.':'Robot bekliyor. Başlangıç yerine koyup görevi başlat.';
$('tas').textContent=T[8]?'Çatalda kutu var':'Çatal boş';
$('cip').innerHTML=A[21]==1?'<span class="cip'+(T[6]?' var':'')+'">Alanda '+(T[6]||0)+' kutu</span>':['A','B','C'].map(function(h,q){var v=(T[7]>>q)&1;return'<span class="cip'+(v?' var':'')+'">Kutu '+h+(v?' alanda':'')+'</span>'}).join('');
$('ayK').textContent=(T[5]&32?'Robot telefondan kaydettiğin değerleri kullanıyor. ':'Robot ayarlar.h\'deki değerleri kullanıyor. ')+'Değiştirdiğin değer anında robota geçer.';
document.querySelectorAll('[data-k],[data-a],#ceB,#b1,#b2,#q1,#q2,#q3').forEach(function(b){b.disabled=!canli||g==1||(b.dataset.a===undefined&&!!is)});
if(g)document.querySelectorAll('#cTest button:not(.i):not(.kapat)').forEach(function(b){b.disabled=true});
ayarYaz();kamera();sensor()}
function iste(yol){var c=new AbortController(),z=setTimeout(function(){c.abort()},800);return fetch(yol,{signal:c.signal,cache:'no-store'}).then(function(r){clearTimeout(z);return r.json().then(function(j){goster(j);if(r.status==409&&yol[1]=='v'){$('ust').className='';$('du').textContent='Robotu başka bir cihaz kullanıyor'}return r.status})}).catch(function(){clearTimeout(z);canli=false;$('ust').className='';$('du').textContent='Robotun WiFi ağına bağlan';$('du2').textContent='Ağın adı MECE309-Robot, adres 192.168.4.1';kamera()})}
setInterval(function(){if(mesgul)return;mesgul=true;iste('/v?i='+ileri+'&d='+donus).then(function(){mesgul=false})},120);
var ADK={G:'Görevi başlat',R:'Göreve devam et',B:'Görevi bitir',Y:'Çatalı kaldır',A:'Çatalı indir',T:'Çatal durumu',N:'Bırakılan +1',Z:'Konumu sıfırla',E:'Motor testi',F:'Düz gitme testi',O:'Dönüş testi',Q:'Tarama testi',P:'Kutuyu takip et',K:'Kutuyu al',X:'Varsayılana döndür'};
document.querySelectorAll('[data-k]').forEach(function(b){b.onclick=function(){if(b.dataset.sor&&!confirm(b.dataset.sor))return;birak();telGunluk(ADK[b.dataset.k]||b.dataset.k);iste('/k?c='+b.dataset.k).then(function(s){if(s==409)yaz('Robot meşgul, birazdan yeniden dene.')})}});
/* DURDUR: cevap gelene kadar tekrar gönder */
var dt=0;function durdur(){birak();yerel={};dt=20;telGunluk('DURDUR');dene()}
function dene(){if(dt--<=0)return;var c=new AbortController(),z=setTimeout(function(){c.abort()},400);fetch('/d',{signal:c.signal,cache:'no-store'}).then(function(r){clearTimeout(z);dt=0;return r.json()}).then(goster).catch(function(){clearTimeout(z);setTimeout(dene,50)})}
$('dur').addEventListener('pointerdown',function(e){e.preventDefault();durdur()});
$('dur').addEventListener('click',function(e){if(e.detail===0)durdur()});   /* klavyeyle (Enter) basılırsa */
/* ölçerek ayarlama */
function oran(id,hedef,enAz,enCok){var v=parseFloat($(id).value.replace(',','.'));if(!(v>=enAz&&v<=enCok)){yaz('Ölçtüğün değeri yaz: '+enAz+' ile '+enCok+' arasında olmalı.');return 0}$(id).value='';return v/hedef}
$('b1').onclick=function(){var q=oran('o1',500,250,1000);if(!q)return;if(T[5]&2)return yaz('Enkoder saymıyor, önce enkoderi düzelt.');ayarla(12,A[12]*q);yaz('Teker çapı düzeltildi. Bir daha dene: 500 mm gitmeli.')};
$('b2').onclick=function(){var q=oran('o2',360,180,720);if(!q)return;if(T[5]&1)ayarla(17,A[17]*q);else ayarla(13,A[13]/q);yaz('Düzeltildi. Bir daha dene: tam tur dönmeli.')};
$('ceB').onclick=function(){var f=[1,3].concat(S[5]>=0?[5]:[]).map(function(q){return Math.abs(S[q]-S[q+1])}),e=Math.min.apply(0,f);if(!(e>=40))return yaz('Sensörlerden biri bandı görmüyor (en küçük fark '+e+'). Bandın üstüne getir ya da sensörü yere yaklaştır.');ayarla(19,e/2);yaz('Çizgi eşiği '+Math.round(e/2)+' yapıldı.')};
function enBuyukKutu(){var en=null,sayi=B[1]||0;for(var i=0;i<sayi;i++){var o=B.slice(2+i*5,7+i*5);if((o[0]==A[22]||o[0]==A[23]||o[0]==A[24])&&(!en||o[3]>en[3]))en=o}return en}
$('q1').onclick=function(){var o=enBuyukKutu();if(!o)return yaz('Kamera kutuyu görmüyor.');ayarla(28,o[3]*5);yaz('Mesafe sabiti '+o[3]*5+' yapıldı.')};
$('q2').onclick=function(){var o=enBuyukKutu();if(!o)return yaz('Kamera kutuyu görmüyor.');ayarla(29,o[1]);yaz('Çatalın ortası '+o[1]+' piksel yapıldı.')};
$('q3').onclick=function(){var o=enBuyukKutu();if(!o)return yaz('Kamera kutuyu görmüyor.');if(A[21]==1)return yaz('Bu ayar etiket modunda kullanılır.');ayarla(30,o[4]/o[3]*1000);yaz('Düz duran etiket oranı ayarlandı.')};
kamera();sensor();
</script></body></html>)HTML";
