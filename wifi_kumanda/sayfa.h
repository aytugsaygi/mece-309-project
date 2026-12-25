// Telefonda açılan arayüz: Sür, Test, Ayarlar, Günlük
// Ayarların sırası Mega'daki ayarlar.h içindeki AYARLAR tablosuyla aynı olmalı.
#pragma once
const char SAYFA[] PROGMEM = R"HTML(<!doctype html>
<html lang="tr"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover,user-scalable=no">
<meta name="theme-color" content="#e4e9e7">
<title>MECE-309 Robot</title>
<style>
:root{--zemin:#e4e9e7;--kagit:#fafbfb;--cizgi:#c6cfcc;--murekkep:#15292f;--soluk:#55686d;--robot:#0b5f78;--kutu:#c8302b;--engel:#b47300;--alan:#1f7a4a;--uyari:#fff3d1}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent;-webkit-user-select:none;user-select:none;-webkit-touch-callout:none}
html,body{margin:0;background:var(--zemin);color:var(--murekkep);font:16px/1.4 "Avenir Next","Roboto",system-ui,sans-serif;overscroll-behavior:none}
main{max-width:520px;margin:auto;padding:0 14px calc(176px + env(safe-area-inset-bottom))}
#ust{position:sticky;top:0;z-index:3;background:var(--zemin);display:flex;gap:10px;align-items:center;max-width:520px;margin:auto;padding:calc(10px + env(safe-area-inset-top)) 14px 10px}
#nokta{flex:none;width:12px;height:12px;border-radius:50%;background:var(--kutu)}
#ust.ok #nokta{background:var(--alan)}#ust.is #nokta{background:var(--engel)}
#ust div{flex:1;min-width:0}#ust b{display:block;font-weight:600}#ust small{display:block;color:var(--soluk);font-size:13.5px}
#sure{font:600 20px/1 ui-monospace,Menlo,monospace;color:var(--soluk)}
section{display:none}section.ac{display:block}
.kart{background:var(--kagit);border:1px solid var(--cizgi);border-radius:10px;padding:12px;margin:12px 0}
.bas{display:flex;align-items:center;gap:8px;margin-bottom:8px}.bas h2{flex:1;margin:0;font-size:17px;font-weight:650}
p.not{margin:6px 0 0;color:var(--soluk);font-size:14px}
canvas{display:block;width:100%;height:auto;background:#f1f4f3;border:1px solid var(--cizgi);border-radius:6px}
button{font:600 15.5px/1.2 "Avenir Next","Roboto",system-ui,sans-serif;color:var(--murekkep);background:#fff;border:1px solid var(--cizgi);border-radius:8px;min-height:46px;padding:8px 12px}
button:active{background:#d5dedb}button:disabled{opacity:.4}
button:focus-visible,input:focus-visible{outline:3px solid var(--robot);outline-offset:2px}
.ana{background:var(--robot);border-color:var(--robot);color:#fff}.ana:active{background:#084a5e}
button.i{flex:none;min-height:0;width:28px;height:28px;padding:0;border-radius:50%;font:italic 700 15px/1 Georgia,serif;color:var(--robot);border-color:var(--robot);background:#fff}
.dgm{display:flex;align-items:center;gap:6px}.dgm>button:first-child{flex:1}
.iki{display:grid;grid-template-columns:1fr 1fr;gap:8px;margin-top:8px}
/* sürüş */
.secim{display:flex;border:1px solid var(--cizgi);border-radius:8px;overflow:hidden;flex:1}
.secim button{flex:1;border:0;border-radius:0;min-height:40px;background:#fff;color:var(--soluk)}
.secim button[aria-pressed=true]{background:var(--robot);color:#fff}
#pad{position:relative;width:100%;max-width:230px;aspect-ratio:1;margin:12px auto 4px;border-radius:50%;background:#fff;border:1px solid var(--cizgi);touch-action:none}
#pad:before,#pad:after{content:"";position:absolute;background:var(--cizgi)}#pad:before{left:50%;top:9%;bottom:9%;width:1px}#pad:after{top:50%;left:9%;right:9%;height:1px}
#top{position:absolute;z-index:1;left:50%;top:50%;width:36%;height:36%;margin:-18% 0 0 -18%;border-radius:50%;background:var(--robot);pointer-events:none}
#oklar{display:grid;grid-template-columns:repeat(3,76px);grid-template-rows:repeat(3,64px);gap:8px;justify-content:center;margin:12px 0 4px;touch-action:none}
#oklar button{font-size:26px;min-height:0;padding:0}#oklar button.bas_{background:var(--robot);color:#fff}
.kay{display:flex;gap:10px;align-items:center;margin-top:10px;font-weight:600}
input[type=range]{flex:1;width:100%;accent-color:var(--robot);height:30px}
/* sensörler */
.izgara{display:grid;grid-template-columns:repeat(3,1fr);gap:6px}
.kut{border:1px solid var(--cizgi);border-radius:8px;padding:6px 8px;background:#fff;min-width:0}
.kut small{display:block;color:var(--soluk);font-size:12.5px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.kut b{display:block;font:650 17px/1.25 "Avenir Next","Roboto",system-ui,sans-serif;font-variant-numeric:tabular-nums}
.kut i{display:block;font-style:normal;color:var(--soluk);font-size:12px;font-variant-numeric:tabular-nums}
.kut.bant{background:var(--uyari);border-color:var(--engel)}.kut.yok b{color:var(--soluk)}
/* görev */
.cipler{display:flex;gap:6px;margin:4px 0 10px;flex-wrap:wrap}
.cip{border:1px solid var(--cizgi);border-radius:20px;padding:3px 10px;font-size:14px;background:#fff}.cip.var{background:var(--alan);color:#fff;border-color:var(--alan)}
/* satırlar (test ve ayarlar) */
.sat{padding:10px 0;border-top:1px solid var(--cizgi)}.sat:first-of-type{border-top:0}
.sat .ust_{display:flex;align-items:center;gap:8px}.sat .ust_ b{flex:1;font-weight:600}
.sat small{display:block;color:var(--soluk);font-size:13.5px;margin-top:2px}
.deg{display:grid;grid-template-columns:46px 1fr 46px;gap:8px;align-items:center;margin-top:8px;text-align:center}
.deg span{font:650 18px/1 "Avenir Next","Roboto",system-ui,sans-serif;font-variant-numeric:tabular-nums}
.deg button{min-height:42px;padding:0;font-size:22px}
.olc{display:flex;gap:8px;margin-top:8px}.olc input{flex:1;min-width:0;font:inherit;padding:0 10px;min-height:44px;border:1px solid var(--cizgi);border-radius:8px;background:#fff;color:inherit;-webkit-user-select:text;user-select:text}
.ac_{display:flex;gap:0;border:1px solid var(--cizgi);border-radius:8px;overflow:hidden;margin-top:8px}.ac_ button{flex:1;border:0;border-radius:0;min-height:40px;background:#fff;color:var(--soluk)}.ac_ button[aria-pressed=true]{background:var(--robot);color:#fff}
h3{margin:18px 0 4px;font-size:15px;color:var(--robot);text-transform:uppercase;letter-spacing:.04em}
/* günlük */
#gun{font:13.5px/1.45 ui-monospace,Menlo,Consolas,monospace;background:#11242a;color:#d9e6e2;border-radius:8px;padding:10px;height:56vh;overflow-y:auto;-webkit-user-select:text;user-select:text;white-space:pre-wrap}
#gun .tel{color:#8fd1e6}
/* alt */
#alt{position:fixed;z-index:4;left:0;right:0;bottom:0;background:var(--kagit);border-top:1px solid var(--cizgi);padding:8px 14px env(safe-area-inset-bottom)}
#alt>div{max-width:492px;margin:auto}
#durS{display:flex;gap:8px;align-items:center}
#dur{flex:1;min-height:66px;font-size:25px;font-weight:700;background:var(--kutu);border:0;color:#fff;border-radius:10px}#dur:active{background:#9b1d18}
#sek{display:grid;grid-template-columns:repeat(4,1fr);margin-top:4px}
#sek button{background:none;border:0;border-radius:0;min-height:50px;color:var(--soluk);padding:0}
#sek button[aria-selected=true]{color:var(--robot);box-shadow:inset 0 -4px 0 var(--robot)}
#balon{position:fixed;z-index:6;max-width:320px;background:var(--murekkep);color:#fff;font-size:14.5px;line-height:1.45;padding:10px 12px;border-radius:8px;box-shadow:0 6px 20px rgba(0,0,0,.25);display:none}
#bil{position:fixed;z-index:5;left:14px;right:14px;bottom:calc(140px + env(safe-area-inset-bottom));max-width:492px;margin:auto;background:var(--murekkep);color:#fff;padding:12px 14px;border-radius:8px;display:none}
.gizli{display:none!important}
@media(prefers-reduced-motion:reduce){*{transition:none!important}}
</style></head><body>
<header id="ust"><i id="nokta"></i><div><b id="du">Robota bağlanılıyor</b><small id="du2"></small></div><span id="sure"></span></header>
<main>
<!-- ======================= SÜR ======================= -->
<section id="s0" class="ac">
<div class="kart"><div class="bas"><h2>Kameranın gördüğü</h2><button class="i" data-i="kam" aria-label="Bilgi">i</button></div>
<canvas id="kam" width="640" height="480" aria-label="Kameranın gördüğü nesneler"></canvas><p class="not" id="kamY"></p></div>

<div class="kart"><div class="bas"><h2>Sürüş</h2><button class="i" data-i="surus" aria-label="Bilgi">i</button></div>
<div class="dgm"><div class="secim" id="mod"><button data-m="0" aria-pressed="true">Joystick</button><button data-m="1" aria-pressed="false">Ok tuşları</button></div><button class="i" data-i="mod" aria-label="Bilgi">i</button></div>
<div id="pad"><div id="top"></div></div>
<div id="oklar" class="gizli"><span></span><button data-o="i" aria-label="İleri">&#9650;</button><span></span><button data-o="s" aria-label="Sola">&#9664;</button><span></span><button data-o="r" aria-label="Sağa">&#9654;</button><span></span><button data-o="g" aria-label="Geri">&#9660;</button><span></span></div>
<div class="kay"><span>Hız</span><input id="hiz" type="range" min="30" max="100" value="70" aria-label="Elle sürüş hızı"><span id="hizY">70</span><button class="i" data-i="hiz" aria-label="Bilgi">i</button></div>
<div class="iki"><div class="dgm"><button data-k="Y">Çatalı kaldır</button><button class="i" data-i="Y" aria-label="Bilgi">i</button></div><div class="dgm"><button data-k="A">Çatalı indir</button><button class="i" data-i="A" aria-label="Bilgi">i</button></div></div>
</div>

<div class="kart"><div class="bas"><h2>Sensörler</h2><button class="i" data-i="sensor" aria-label="Bilgi">i</button></div>
<div class="izgara" id="sen"></div></div>

<div class="kart"><div class="bas"><h2>Görev</h2><button class="i" data-i="gorev" aria-label="Bilgi">i</button></div>
<p class="not" id="gorY" style="margin:0 0 6px"></p>
<div class="cipler" id="cip"></div>
<div id="g0"><div class="dgm"><button class="ana" data-k="G" data-sor="Robot alanın A kenarının önünde, sahaya bakıyor mu? Robot kendi başına yürüyecek.">Görevi başlat</button><button class="i" data-i="G" aria-label="Bilgi">i</button></div></div>
<div id="g2" class="gizli"><div class="dgm"><button class="ana" data-k="R" data-sor="Robot kendi başına yürümeye devam edecek. Hazır mı?">Göreve devam et</button><button class="i" data-i="R" aria-label="Bilgi">i</button></div></div>
<div class="iki"><div class="dgm"><button data-k="B" data-sor="Görev bitirilsin mi?">Görevi bitir</button><button class="i" data-i="B" aria-label="Bilgi">i</button></div><div class="dgm"><button data-k="Z" data-sor="Robot şu an başlangıç yerinde mi (A kenarının önü, sahaya bakarak)?">Konumu sıfırla</button><button class="i" data-i="Z" aria-label="Bilgi">i</button></div></div>
<div class="iki"><div class="dgm"><button data-k="T" id="tas">Çatal boş</button><button class="i" data-i="T" aria-label="Bilgi">i</button></div><div class="dgm"><button data-k="N">Bırakılan +1</button><button class="i" data-i="N" aria-label="Bilgi">i</button></div></div>
</div>
</section>

<!-- ======================= TEST ======================= -->
<section id="s1">
<div class="kart"><div class="bas"><h2>Hareket testleri</h2></div>
<div class="sat"><div class="ust_"><b>Motorlar</b><button class="i" data-i="E" aria-label="Bilgi">i</button><button data-k="E" data-sor="Tekerler havada mı?">Başlat</button></div><small>Tekerler havadayken: sol ileri, sol geri, sağ ileri, sağ geri</small></div>
<div class="sat"><div class="ust_"><b>Düz gitme (500 mm)</b><button class="i" data-i="F" aria-label="Bilgi">i</button><button data-k="F" data-sor="Robotun önünde 1 m boşluk var mı?">Başlat</button></div><small>Gittiği mesafeyi ölçüp yaz</small>
<div class="olc"><input id="o1" inputmode="numeric" placeholder="Ölçtüğün mm"><button id="b1">Düzelt</button></div></div>
<div class="sat"><div class="ust_"><b>Dönüş (tam tur)</b><button class="i" data-i="O" aria-label="Bilgi">i</button><button data-k="O" data-sor="Robotun çevresi boş mu?">Başlat</button></div><small>Kaç derece döndüğünü yaz</small>
<div class="olc"><input id="o2" inputmode="numeric" placeholder="Döndüğü derece"><button id="b2">Düzelt</button></div></div>
<div class="sat"><div class="ust_"><b>Tarama</b><button class="i" data-i="Q" aria-label="Bilgi">i</button><button data-k="Q" data-sor="Robotun çevresi boş mu?">Başlat</button></div><small>Yavaşça döner, kutu görünce durur</small></div>
<div class="sat"><div class="ust_"><b>Kutuyu takip et</b><button class="i" data-i="P" aria-label="Bilgi">i</button><button data-k="P" data-sor="Kutu robotun 1 m kadar önünde mi?">Başlat</button></div><small>Kutuya döner ve yaklaşır, çatalı kullanmaz</small></div>
<div class="sat"><div class="ust_"><b>Kutuyu al</b><button class="i" data-i="K" aria-label="Bilgi">i</button><button data-k="K" data-sor="Kutu robotun hemen önünde mi?">Başlat</button></div><small>Çaprazsa karşısına geçer, hizalanır, çatalı sokar, kaldırır</small></div>
</div>
<div class="kart"><div class="bas"><h2>Kalibrasyon yardımcıları</h2></div>
<div class="sat"><div class="ust_"><b>Çizgi eşiği</b><button class="i" data-i="ce" aria-label="Bilgi">i</button><button id="ceB">Ayarla</button></div><small id="ceY">Sensörleri bandın üstüne getir</small></div>
<div class="sat"><div class="ust_"><b>Kutu mesafesi</b><button class="i" data-i="q1" aria-label="Bilgi">i</button><button id="q1">Ayarla</button></div><small>Kutu kameranın tam 50 cm önünde</small></div>
<div class="sat"><div class="ust_"><b>Çatalın ortası</b><button class="i" data-i="q2" aria-label="Bilgi">i</button><button id="q2">Ayarla</button></div><small>Kutu çatalın tam önünde, ortalı</small></div>
<div class="sat"><div class="ust_"><b>Düz duran etiket</b><button class="i" data-i="q3" aria-label="Bilgi">i</button><button id="q3">Ayarla</button></div><small>Kutunun etiketli yüzü kameraya tam bakıyor</small></div>
</div>
</section>

<!-- ======================= AYARLAR ======================= -->
<section id="s2"><div id="ay"></div>
<div class="kart"><div class="bas"><h2>Varsayılana dön</h2><button class="i" data-i="X" aria-label="Bilgi">i</button></div><p class="not" id="ayK" style="margin:0 0 8px"></p>
<button data-k="X" style="width:100%" data-sor="Bütün ayarlar ayarlar.h'deki değerlere dönsün mü?">Bütün ayarları varsayılana döndür</button></div>
</section>

<!-- ======================= GÜNLÜK ======================= -->
<section id="s3"><div class="kart"><div class="bas"><h2>Günlük</h2><button class="i" data-i="gunluk" aria-label="Bilgi">i</button><button id="gunT">Ekranı temizle</button></div>
<div id="gun" aria-live="polite"></div></div></section>
</main>

<div id="alt"><div><div id="durS"><button id="dur">DURDUR</button><button class="i" data-i="dur" aria-label="Bilgi">i</button></div>
<nav id="sek" role="tablist"><button role="tab">Sür</button><button role="tab">Test</button><button role="tab">Ayarlar</button><button role="tab">Günlük</button></nav></div></div>
<div id="balon" role="tooltip"></div><div id="bil" role="status"></div>
<script>
var $=function(i){return document.getElementById(i)},ileri=0,donus=0,mesgul=false,sekme=0,T=[],S=[],B=[],A=[],J={},canli=false,yerel={},gunluk={},gunSon=-1;
var AD=['Bekliyor','Kutu arıyor','Kutuya gidiyor','Kutuyu alıyor','Alana gidiyor','Kutuyu bırakıyor','Görev bitti'];
var BILGI={
kam:"HuskyLens Arduino'ya görüntü göndermez; yalnız gördüğü nesnelerin numarasını, yerini ve boyunu gönderir. Burada o nesneler kameradaki yerlerinde kutu olarak çizilir. Yanındaki cm, kameraya tahmini uzaklık: Test sekmesindeki \"Kutu mesafesi\" ayarlandıysa doğrudur.",
surus:"Robotu elle sürmek için. Bırakınca robot durur. Görev sürerken sürmeye başlarsan görev duraklar ve kontrol sana geçer. Bilgisayarda klavyenin ok tuşları da çalışır, boşluk tuşu DURDUR'dur.",
mod:"Joystick: parmağını daireye koy, gitmek istediğin yöne kaydır. Ok tuşları: basılı tuttuğun sürece o yöne gider.",
hiz:"Elle sürüşte en yüksek hız. Görevdeki hızlar Ayarlar sekmesinde.",
Y:"Çatalı üst açıya kaldırır (Ayarlar → Çatalın üst açısı).",A:"Çatalı alt açıya indirir (Ayarlar → Çatalın alt açısı).",
sensor:"Çizgi: sensörün okuması / açılışta ölçülen zemin değeri. Fark çizgi eşiğinden büyükse \"Bant\" yazar ve kutu sarı olur. Robotu açarken çizgi sensörleri bandın üstünde olmamalı. Ultrasonik: önündeki cismin uzaklığı (\"boş\": 1 m içinde bir şey yok). Enkoder: teker dönünce artan sayaç. Yön: robotun açısı (sola dönünce artar). Konum: görev başlangıcına göre robotun yeri (mm). Çatal: servo açısı ve kutu oturdu anahtarı.",
gorev:"Robot üç kutuyu bulup alır ve bırakma alanına bırakır. Robot alanın yerini görev başladığı noktaya göre bilir.",
G:"Robotu alanın A kenarının önüne, sahaya bakacak şekilde koy ve bas (uzaklık: Ayarlar → Başlangıç mesafesi). Robot kendi başına çalışır, 10 dakika saymaya başlar.",
R:"DURDUR'dan sonra göreve kaldığı yerden devam eder: çatalda kutu varsa alana, yoksa kutu aramaya gider. Robotu elle başka yere sürdüysen konumu takip etmeye devam eder.",
B:"Görevi bitirir. Robot bekler, kontrol sende kalır.",
Z:"Robotu elle başlangıç yerine (A kenarının önü, sahaya bakarak) koyduysan bas: robot konumunu sıfırlar ve alanın yerini yeniden bilir.",
T:"Çatalda kutu var mı bilgisini düzeltir. Kutuyu elle çatala koyduysan ya da çataldan aldıysan kullan.",
N:"Alana elle bir kutu koyduysan bırakılan kutu sayısını bir artırır.",
dur:"Robotu hemen durdurur. Görev sürüyorsa duraklar ve kontrol sana geçer; devam etmek için \"Göreve devam et\". Bilgisayarda boşluk tuşu.",
E:"Tekerler havadayken bas. Sırayla sol ileri, sol geri, sağ ileri, sağ geri döner. \"İleri\"de geri dönen teker için Ayarlar'da o motoru ters çevir.",
F:"Robot 500 mm düz gider. Gittiği mesafeyi metreyle ölçüp kutuya yaz, Düzelt'e bas: teker çapı (enkoder yoksa en yüksek hız) düzelir. Sonra bir daha dene.",
O:"Robot sola tam tur döner. Kaç derece döndüğünü yaz, Düzelt'e bas: jiroskop çarpanı (jiroskop yoksa tekerler arası) düzelir.",
Q:"Robot yavaşça döner, kamerada kutu görünce durur. Kutuyu görmeden geçip gidiyorsa Ayarlar → Tarama hızını azalt.",
P:"Kutuyu 1 m kadar önüne koy. Robot kutuya döner ve son yaklaşma mesafesine kadar gelir. Uzaklık ve yön Günlük sekmesinde yazar.",
K:"Kutuyu robotun hemen önüne koy (ya da takip testinden sonra bas). Robot kutu çaprazsa karşısına geçer, hizalanır, çatalı sokar, kaldırır ve alıp almadığını Günlük'e yazar.",
ce:"Ön ve arka çizgi sensörlerini bandın üstüne getir, bas. Eşik, bant ile zemin arasındaki farkın yarısı olur. Robot açılırken sensörler zeminde olmalıydı.",
q1:"Kutuyu kameranın tam 50 cm önüne, etiketli yüzü kameraya bakacak şekilde koy, bas. Mesafe sabiti ayarlanır; robot kutuya uzaklığı buna göre hesaplar.",
q2:"Kutuyu alınacakmış gibi çatalın tam önüne, ortalı koy, bas. Robot çatalı sokmadan önce etiketi görüntüde bu yere getirir.",
q3:"Kutuyu etiketli yüzü kameraya tam bakacak şekilde 30-40 cm önüne koy, bas. Robot kutunun çapraz durduğunu buna göre anlar.",
X:"Bütün ayarları ayarlar.h'deki değerlere döndürür. Telefondan yaptığın ayarlar silinir.",
gunluk:"Robotun ne yaptığını ve neden yaptığını yazar (mavi satırlar telefondan gönderilen komutlar). Bir sorun olunca buraya bak, ekran görüntüsünü at."};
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
[12,'Teker çapı','Test sekmesindeki düz gitme testiyle düzeltilir.','mm',10,1,400,1000],
[13,'Tekerler arası','İki tekerin yere değdiği noktalar arası. Jiroskop yoksa dönüş testiyle düzeltilir.','mm',10,5,800,3000],
[14,'Çizgi sensörlerinin yeri','Teker ekseninden ön çizgi sensörlerine uzaklık. Cetvelle ölç.','mm',1,1,0,300],
[15,'Kutunun yeri','Kutu çatala tam oturunca kutunun ortası teker ekseninin ne kadar önünde. Cetvelle ölç.','mm',1,5,50,400],
[16,'Kameranın yeri','Teker ekseninden kameraya uzaklık (kamera eksenin önündeyse artı).','mm',1,5,-100,300],
[17,'Jiroskop çarpanı','Test sekmesindeki dönüş testiyle düzeltilir.','',1000,1,800,1200],
[18,'Jiroskop yönü','Robot sola dönünce Sensörler\'deki yön azalıyorsa Ters yap.','',1,1,0,1,['Normal','Ters']],
['Sensörler'],
[19,'Çizgi eşiği','Çizgi sensörünün okuması zeminden bu kadar farklıysa bant sayılır. Test sekmesinde "Çizgi eşiği" ile bulunur.','',1,10,20,600],
[20,'Engel mesafesi','Ön ultrasoniklerden biri bundan yakın ölçerse robot engel var sayar.','cm',1,1,8,80],
['Kamera'],
[21,'Kamera modu','Etiket: HuskyLens Tag Recognition (kutular, kolon ve engel etiketli). Renk: Color Recognition (kutular ve engel renginden).','',1,1,0,1,['Etiket','Renk']],
[22,'Kutu A\'nın ID\'si','HuskyLens\'te Kutu 1\'in etiketine verilen numara. Renk modunda kutunun renginin numarası.','',1,1,0,20],
[23,'Kutu B\'nin ID\'si','Kutu 2\'nin etiketi. Renk modunda 0.','',1,1,0,20],
[24,'Kutu C\'nin ID\'si','Kutu 3\'ün etiketi. Renk modunda 0.','',1,1,0,20],
[25,'Kolon D\'nin ID\'si','Kolonun A kenarına bakan yüzündeki etiket. Yoksa 0.','',1,1,0,20],
[26,'Kolon E\'nin ID\'si','Kolonun B kenarına bakan yüzündeki etiket. Yoksa 0.','',1,1,0,20],
[27,'Engelin ID\'si','Engelin etiketi. Renk modunda engelin renginin numarası.','',1,1,0,20],
[28,'Mesafe sabiti','Kameranın kutuya uzaklığı bundan hesaplanır. Test sekmesinde "Kutu mesafesi" ile bulunur.','',1,5,20,2000],
[29,'Çatalın ortası','Kutu çatalın tam önündeyken etiketin görüntüdeki yatay yeri. Test sekmesinde "Çatalın ortası" ile bulunur.','px',1,1,60,260],
[30,'Düz duran etiketin oranı','Kutu tam karşıdayken etiketin boyu/eni. Test sekmesinde "Düz duran etiket" ile bulunur.','',1000,10,500,1300],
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
function telGunluk(m){var t=Date.now();gunluk['t'+t+Math.random()]={n:t,m:saat()+'  '+m,tel:1};gunCiz()}
/* bilgi balonu */
var balon=$('balon'),balonSahibi=null;
function balonAc(b){var r=b.getBoundingClientRect();balon.textContent=BILGI[b.dataset.i]||b.dataset.t||'';balon.style.display='block';var w=balon.offsetWidth,h=balon.offsetHeight,x=Math.min(Math.max(8,r.right-w),innerWidth-w-8),y=r.top-h-8;if(y<8)y=r.bottom+8;balon.style.left=x+'px';balon.style.top=y+'px';balonSahibi=b}
function balonKapat(){balon.style.display='none';balonSahibi=null}
document.addEventListener('click',function(e){var b=e.target.closest&&e.target.closest('button.i');if(b){e.stopPropagation();if(balonSahibi===b&&!matchMedia('(hover:hover)').matches)balonKapat();else balonAc(b);return}if(!balon.contains(e.target))balonKapat()},true);
document.addEventListener('mouseover',function(e){var b=e.target.closest&&e.target.closest('button.i');if(b&&matchMedia('(hover:hover)').matches)balonAc(b)});
document.addEventListener('mouseout',function(e){var b=e.target.closest&&e.target.closest('button.i');if(b&&matchMedia('(hover:hover)').matches)balonKapat()});
addEventListener('scroll',balonKapat,{passive:true});
/* sekmeler */
function sec(n){sekme=n;[0,1,2,3].forEach(function(k){$('s'+k).className=k==n?'ac':'';$('sek').children[k].setAttribute('aria-selected',k==n)});scrollTo(0,0);birak();balonKapat();if(n==3)gunCiz()}
[].forEach.call($('sek').children,function(b,n){b.onclick=function(){sec(n)}});
/* ayar listesi */
var AYH='';AY.forEach(function(a){if(a.length==1){AYH+=(AYH?'</div>':'')+'<h3>'+a[0]+'</h3><div class="kart">';return}
AYH+='<div class="sat"><div class="ust_"><b>'+a[1]+'</b><button class="i" data-t="'+a[2].replace(/"/g,'&quot;')+'" aria-label="Bilgi">i</button></div>'+
(a[8]?'<div class="ac_">'+a[8].map(function(s,k){return'<button data-a="'+a[0]+'" data-v="'+k+'" aria-pressed="false">'+s+'</button>'}).join('')+'</div>':
'<div class="deg"><button data-a="'+a[0]+'" data-y="-'+a[5]+'" aria-label="Azalt">−</button><span id="v'+a[0]+'">?</span><button data-a="'+a[0]+'" data-y="'+a[5]+'" aria-label="Artır">+</button></div><input type="range" id="r'+a[0]+'" data-a="'+a[0]+'" min="'+a[6]+'" max="'+a[7]+'" step="'+a[5]+'" aria-label="'+a[1]+'">')+'</div>'});
$('ay').innerHTML=AYH+'</div>';
function goster_(a,v){if(v===undefined)return'?';var d=a[4],s=d>1?(v/d).toFixed(d>=1000?3:1):String(v);return s+(a[3]=='°'||a[3]=='%'?a[3]:a[3]?' '+a[3]:'')}
function ayarYaz(){AY.forEach(function(a){if(a.length==1)return;var n=a[0],v=yerel[n]?yerel[n].v:A[n];if(a[8]){document.querySelectorAll('[data-a="'+n+'"][data-v]').forEach(function(b){b.setAttribute('aria-pressed',v==+b.dataset.v)});return}$('v'+n).textContent=goster_(a,v);var r=$('r'+n);if(v!==undefined&&document.activeElement!==r)r.value=v})}
function ayarla(n,v){if(isNaN(v))return;var a=AY.filter(function(x){return x[0]===n})[0];if(a)v=Math.min(a[7],Math.max(a[6],v));yerel[n]={v:Math.round(v),t:Date.now(),g:0};ayarYaz()}
document.querySelectorAll('[data-a][data-y]').forEach(function(b){b.onclick=function(){var n=+b.dataset.a,v=yerel[n]?yerel[n].v:A[n];if(v===undefined)return yaz('Önce robota bağlan.');ayarla(n,v+ +b.dataset.y)}});
document.querySelectorAll('[data-a][data-v]').forEach(function(b){b.onclick=function(){if(A[+b.dataset.a]===undefined)return yaz('Önce robota bağlan.');ayarla(+b.dataset.a,+b.dataset.v)}});
document.querySelectorAll('input[type=range][data-a]').forEach(function(r){r.oninput=function(){if(A[+r.dataset.a]===undefined)return;ayarla(+r.dataset.a,+r.value)}});
setInterval(function(){var su=Date.now();for(var n in yerel){var y=yerel[n];if(A[n]==y.v&&y.g){delete yerel[n];continue}if(A[n]==y.v&&!y.g&&su-y.t>400){delete yerel[n];continue}
if(y.g&&su-y.g>9000){delete yerel[n];ayarYaz();yaz('Ayar robota ulaşmadı. Görev sürüyorsa önce DURDUR.');continue}
if(!y.g&&su-y.t>400&&!J.bekliyor&&canli&&T[9]!=1&&!(T[5]&16)){y.g=su;iste('/a?n='+n+'&v='+y.v).then(function(s){if(s!=200)y.g=0});return}}},150);
/* sürüş */
var pad=$('pad'),tp=$('top'),basili=null,ok={};
function k(){return $('hiz').value/100}
$('hiz').oninput=function(){$('hizY').textContent=this.value};
function tut(e){var r=pad.getBoundingClientRect(),x=(e.clientX-r.left)/r.width*2-1,y=(e.clientY-r.top)/r.height*2-1,m=Math.hypot(x,y);if(m>1){x/=m;y/=m}
tp.style.left=50+x*32+'%';tp.style.top=50+y*32+'%';if(Math.abs(y)<.12)y=0;if(Math.abs(x)<.15)x=0;ileri=Math.round(-y*100*k());donus=Math.round(x*70*k())}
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
var tus={};function klavye(){if(basili!==null)return;ileri=Math.round(((tus.ArrowUp?1:0)-(tus.ArrowDown?1:0))*100*k());donus=Math.round(((tus.ArrowRight?1:0)-(tus.ArrowLeft?1:0))*70*k())}
addEventListener('keydown',function(e){if(e.target.tagName=='INPUT')return;if(e.code=='Space'){e.preventDefault();durdur()}else if(/^Arrow/.test(e.key)&&sekme==0){e.preventDefault();tus[e.key]=1;klavye()}});
addEventListener('keyup',function(e){if(/^Arrow/.test(e.key)){tus[e.key]=0;klavye()}});addEventListener('blur',function(){tus={};birak()});
/* çizimler */
function ad(id){var r=A[21]==1;if(id==A[22])return r?'Kutu':'Kutu A';if(!r&&id==A[23])return'Kutu B';if(!r&&id==A[24])return'Kutu C';if(!r&&id==A[25])return'Kolon D';if(!r&&id==A[26])return'Kolon E';if(id==A[27])return r?'Engel':'Engel F';return'ID '+id}
function renk(id){if(id==A[22]||id==A[23]||id==A[24])return'#c8302b';if(id==A[25]||id==A[26])return'#1f7a4a';if(id==A[27])return'#b47300';return'#55686d'}
function boy(id){return id==A[25]||id==A[26]?150:id==A[27]?70:60}
function kamera(){var c=$('kam'),g=c.getContext('2d'),n=0;g.clearRect(0,0,640,480);g.strokeStyle='#c6cfcc';g.lineWidth=2;g.beginPath();g.moveTo(320,0);g.lineTo(320,480);g.stroke();
if(A[29]){g.setLineDash([10,8]);g.strokeStyle='#0b5f78';g.beginPath();g.moveTo(A[29]*2,0);g.lineTo(A[29]*2,480);g.stroke();g.setLineDash([])}
var sayi=B[1]||0,dolu=[];if(canli&&(T[5]&8))for(var i=0;i<sayi;i++){var o=B.slice(2+i*5,7+i*5);if(o.length<5)break;n++;var r=renk(o[0]),sol=(o[1]-o[3]/2)*2,ust=(o[2]-o[4]/2)*2;g.strokeStyle=r;g.lineWidth=6;g.strokeRect(sol,ust,o[3]*2,o[4]*2);
var cm=A[28]&&o[3]?Math.round(A[28]*100*(boy(o[0])/60)/o[3]/10):0,yazi=ad(o[0])+(cm?' ~'+cm+' cm':'');g.font='600 26px system-ui,sans-serif';var tw=g.measureText(yazi).width,x=Math.min(Math.max(4,sol),636-tw),y=Math.max(28,ust-10);
for(var t=0;t<8&&dolu.some(function(q){return x<q[0]+q[2]&&q[0]<x+tw&&Math.abs(q[1]-y)<30});t++)y+=32;dolu.push([x,y,tw]);g.fillStyle='rgba(241,244,243,.85)';g.fillRect(x-3,y-24,tw+6,30);g.fillStyle=r;g.fillText(yazi,x,y)}
$('kamY').textContent=!canli?'':!(T[5]&8)?'Kamera cevap vermiyor. HuskyLens I2C modunda mı, kabloları takılı mı?':n?'Kesikli mavi çizgi: çatalın ortası.':'Öğretilen hiçbir nesne görünmüyor.'}
function kutu(ad_,deg,cls){return'<div class="kut'+(cls?' '+cls:'')+'"><small>'+ad_+'</small><b>'+deg+'</b></div>'}
function sensor(){var es=A[19]||150,h=[];function cz(ad_,q){var v=S[q],z=S[q+1];if(v===undefined)return kutu(ad_,'?');if(v<0)return kutu(ad_,'takılı değil','yok');var b=Math.abs(v-z)>es;return kutu(ad_,(b?'Bant':'Zemin')+'<i>'+v+' / zemin '+z+'</i>',b?'bant':'')}
function us(ad_,v){return kutu(ad_,v===undefined?'?':v>=999||v<=0?'boş':v+' cm',v>0&&v<(A[20]||25)?'bant':'')}
h.push(cz('Sol çizgi',1),cz('Sağ çizgi',3),cz('Arka çizgi',5),us('Sol ultrasonik',S[7]),us('Sağ ultrasonik',S[8]),us('Arka ultrasonik',S[9]),
kutu('Sol enkoder',S[10]===undefined?'?':S[10]),kutu('Sağ enkoder',S[11]===undefined?'?':S[11]),kutu('Yön (jiroskop)',T[5]===undefined?'?':(T[5]&1?T[4]+'°':T[4]+'° (jiro yok)')),
kutu('Konum x / y',T[2]===undefined?'?':(T[2]/10).toFixed(0)+' / '+(T[3]/10).toFixed(0)+' cm'),kutu('Çatal',T[11]===undefined?'?':T[11]+'°'),kutu('Kutu oturdu',T[12]===undefined?'?':A[3]?(T[12]?'basılı':'basılı değil'):'anahtar yok',A[3]?'':'yok'));
$('sen').innerHTML=h.join('')}
function gunCiz(){if(sekme!=3)return;var d=$('gun'),alt=d.scrollTop+d.clientHeight>=d.scrollHeight-20,l=Object.keys(gunluk).map(function(k){return gunluk[k]}).sort(function(a,b){return a.n-b.n}).slice(-200);
d.innerHTML=l.map(function(x){return'<div'+(x.tel?' class="tel"':'')+'>'+x.m.replace(/&/g,'&amp;').replace(/</g,'&lt;')+'</div>'}).join('');if(alt)d.scrollTop=d.scrollHeight}
$('gunT').onclick=function(){gunluk={};gunCiz()};
/* durum */
function sayi(s){return(s||'').split(',').map(Number)}
function goster(j){J=j;T=j.t?sayi(j.t):[];S=j.s?sayi(j.s):[];B=j.b?sayi(j.b):[];(j.a||[]).forEach(function(s){var v=sayi(s);for(var n=2;n<v.length;n++)A[v[1]+n-2]=v[n]});
var yeni=false,simdi=Date.now();(j.g||[]).forEach(function(s,q){var c=s.indexOf(','),key='r'+s;if(!gunluk[key]){gunluk[key]={n:simdi+q/100,m:saat()+'  '+s.slice(c+1)};yeni=true}});if(yeni)gunCiz();
canli=j.yas<1500&&T.length>13;var g=canli?T[9]:0,is=j.bekliyor||T[5]&16;
$('ust').className=!canli?'':is||g==1?'is':'ok';
$('du').textContent=!canli?'Mega cevap vermiyor':g==1?AD[T[1]]:g==2?'Duraklatıldı, kontrol sende':is?'Komut uygulanıyor':T[1]==6?'Görev bitti':'Hazır, kontrol sende';
$('du2').textContent=!canli?'Robotun pili açık mı? Telefon MECE309-Robot ağında mı?':(T[6]||0)+' kutu alanda'+(T[8]?' · çatalda kutu var':'');
var kal=T[13];$('sure').textContent=canli&&g?Math.floor(kal/60)+':'+('0'+kal%60).slice(-2):'';
$('g0').className=g?'gizli':'';$('g2').className=g==2?'':'gizli';
$('gorY').textContent=!canli?'':g==1?AD[T[1]]+'. DURDUR ya da sürüş kontrolü görevi duraklatır.':g==2?'Robotu sürebilirsin. Devam edince kaldığı yerden sürer.':'Robot bekliyor.';
$('tas').textContent=T[8]?'Çatalda kutu var':'Çatal boş';
$('cip').innerHTML=A[21]==1?'<span class="cip'+(T[6]?' var':'')+'">Alanda '+(T[6]||0)+' kutu</span>':['A','B','C'].map(function(h,q){return'<span class="cip'+((T[7]>>q)&1?' var':'')+'">Kutu '+h+((T[7]>>q)&1?' alanda':'')+'</span>'}).join('');
$('ayK').textContent=T[5]&32?'Robot telefondan kaydettiğin değerleri kullanıyor.':'Robot ayarlar.h\'deki değerleri kullanıyor.';
document.querySelectorAll('[data-k],[data-a],#ceB,#b1,#b2,#q1,#q2,#q3').forEach(function(b){b.disabled=!canli||g==1||(b.dataset.a===undefined&&!!is)});
document.querySelectorAll('#s1 button:not(.i)').forEach(function(b){if(g)b.disabled=true});
ayarYaz();if(sekme==0){kamera();sensor()}}
function iste(yol){var c=new AbortController(),z=setTimeout(function(){c.abort()},800);return fetch(yol,{signal:c.signal,cache:'no-store'}).then(function(r){clearTimeout(z);return r.json().then(function(j){goster(j);if(r.status==409&&yol[1]=='v'){$('ust').className='';$('du').textContent='Robotu başka bir telefon kullanıyor'}return r.status})}).catch(function(){clearTimeout(z);canli=false;$('ust').className='';$('du').textContent='Robotun WiFi ağına bağlan';$('du2').textContent='Ağın adı: MECE309-Robot, adres: 192.168.4.1'})}
setInterval(function(){if(mesgul)return;mesgul=true;iste('/v?i='+ileri+'&d='+donus).then(function(){mesgul=false})},120);
var ADK={G:'Görevi başlat',R:'Göreve devam et',B:'Görevi bitir',Y:'Çatalı kaldır',A:'Çatalı indir',T:'Çatal durumu',N:'Bırakılan +1',Z:'Konumu sıfırla',E:'Motor testi',F:'Düz gitme testi',O:'Dönüş testi',Q:'Tarama testi',P:'Kutuyu takip et',K:'Kutuyu al',X:'Varsayılana dön'};
document.querySelectorAll('[data-k]').forEach(function(b){b.onclick=function(){if(b.dataset.sor&&!confirm(b.dataset.sor))return;birak();telGunluk('Telefon: '+(ADK[b.dataset.k]||b.dataset.k));iste('/k?c='+b.dataset.k).then(function(s){if(s==409)yaz('Robot meşgul, birazdan yeniden dene.')})}});
/* DURDUR: cevap gelene kadar tekrar gönder */
var dt=0;function durdur(){birak();yerel={};dt=20;telGunluk('Telefon: DURDUR');dene()}
function dene(){if(dt--<=0)return;var c=new AbortController(),z=setTimeout(function(){c.abort()},400);fetch('/d',{signal:c.signal,cache:'no-store'}).then(function(r){clearTimeout(z);dt=0;return r.json()}).then(goster).catch(function(){clearTimeout(z);setTimeout(dene,50)})}
$('dur').addEventListener('pointerdown',function(e){e.preventDefault();durdur()});
/* ölçerek ayarlama */
function oran(id,hedef,enAz,enCok){var v=parseFloat($(id).value.replace(',','.'));if(!(v>=enAz&&v<=enCok)){yaz('Ölçtüğün değeri yaz: '+enAz+' ile '+enCok+' arasında olmalı.');return 0}$(id).value='';return v/hedef}
$('b1').onclick=function(){var q=oran('o1',500,250,1000);if(!q)return;if(T[5]&2)return yaz('Enkoder saymıyor, önce enkoderi düzelt.');ayarla(12,A[12]*q);yaz('Teker çapı düzeltildi. Bir daha dene: 500 mm gitmeli.')};
$('b2').onclick=function(){var q=oran('o2',360,180,720);if(!q)return;if(T[5]&1)ayarla(17,A[17]*q);else ayarla(13,A[13]/q);yaz('Düzeltildi. Bir daha dene: tam tur dönmeli.')};
$('ceB').onclick=function(){var f=[1,3].concat(S[5]>=0?[5]:[]).map(function(q){return Math.abs(S[q]-S[q+1])}),e=Math.min.apply(0,f);if(!(e>=40))return yaz('Sensörlerden biri bandı görmüyor (en küçük fark '+e+'). Bandın üstüne getir ya da sensörü yere yaklaştır.');ayarla(19,e/2);yaz('Çizgi eşiği '+Math.round(e/2)+' yapıldı.')};
function enBuyukKutu(){var en=null,sayi=B[1]||0;for(var i=0;i<sayi;i++){var o=B.slice(2+i*5,7+i*5);if((o[0]==A[22]||o[0]==A[23]||o[0]==A[24])&&(!en||o[3]>en[3]))en=o}return en}
$('q1').onclick=function(){var o=enBuyukKutu();if(!o)return yaz('Kamera kutuyu görmüyor.');ayarla(28,o[3]*5);yaz('Mesafe sabiti '+o[3]*5+' yapıldı.')};
$('q2').onclick=function(){var o=enBuyukKutu();if(!o)return yaz('Kamera kutuyu görmüyor.');ayarla(29,o[1]);yaz('Çatalın ortası '+o[1]+' piksel yapıldı.')};
$('q3').onclick=function(){var o=enBuyukKutu();if(!o)return yaz('Kamera kutuyu görmüyor.');if(A[21]==1)return yaz('Bu ayar etiket modunda kullanılır.');ayarla(30,o[4]/o[3]*1000);yaz('Düz duran etiket oranı ayarlandı.')};
sec(0);
</script></body></html>)HTML";
