// Rehberdeki bağlantı görsellerini üretir.  Çalıştırma: node gorseller/kaynak/ciz.js
// Pin değişirse aşağıdaki tabloyu düzeltip yeniden çalıştırın (Google Chrome gerekir).
// Yalnız bazılarını üretmek için adının başını yazın: node gorseller/kaynak/ciz.js 10 11
const fs = require("fs"), path = require("path"), os = require("os"), cp = require("child_process");
const CIKTI = path.join(__dirname, "..");
const CHROME = ["C:/Program Files/Google/Chrome/Application/chrome.exe", "C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe", "/usr/bin/google-chrome", "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome"].find(fs.existsSync);
const R = { kirmizi: "#d62828", siyah: "#222", turuncu: "#f08c00", mavi: "#1c6dd0", yesil: "#2b8a3e", sari: "#d9a400", mor: "#7b3fb5", kahve: "#7a4a1f", gri: "#777" };
const KAYNAK = { MEGA: ["#0b7285", "Mega"], BES: ["#d62828", "Mega 5V"], GND: ["#222", "Ortak GND"], XL: ["#e8590c", "XL4015 5.0 V"], LM: ["#c2255c", "LM2596 5.0 V"], PIL: ["#a61e4d", "Pil + (sigorta ve anahtardan sonra)"], MOTOR: ["#495057", "Motor"], D1: ["#5f3dc4", "D1 mini"], BOS: ["#adb5bd", "BOŞ"], DIR: ["#5f3dc4", ""] };
const esc = s => String(s).replace(/&/g, "&amp;").replace(/</g, "&lt;");
const T = (x, y, s, o = {}) => `<text x="${x}" y="${y}" font-size="${o.b || 20}" font-weight="${o.k || 400}" fill="${o.r || "#1b1f23"}" text-anchor="${o.h || "start"}" dominant-baseline="middle">${esc(s)}</text>`;
const K = (x, y, w, h, d, c = "#343a40", r = 12, sw = 2.5) => `<rect x="${x}" y="${y}" width="${w}" height="${h}" rx="${r}" fill="${d}" stroke="${c}" stroke-width="${sw}"/>`;
const C = (p, c, w = 6, e = "") => `<path d="${p}" fill="none" stroke="${c}" stroke-width="${w}" stroke-linecap="round" stroke-linejoin="round" ${e}/>`;
const svg = (w, h, g) => `<svg xmlns="http://www.w3.org/2000/svg" width="${w}" height="${h}" viewBox="0 0 ${w} ${h}" font-family="Segoe UI, Open Sans, Arial, sans-serif"><rect width="${w}" height="${h}" fill="#fff"/>${g}</svg>`;

// Mega'nın üstten görünüşü (USB solda). vurgu: {pin: renk}
function mega(x, y, vurgu) {
  const A = 27; let g = K(x, y, 1120, 330, "#e3f4f6", "#0b7285", 16);
  g += K(x - 22, y + 55, 70, 70, "#ced4da") + T(x + 13, y + 90, "USB", { h: "middle", b: 17, k: 700 });
  g += K(x - 22, y + 230, 60, 60, "#343a40") + T(x + 8, y + 260, "DC jak", { h: "middle", b: 14, r: "#fff" });
  g += T(x + 470, y + 165, "ARDUINO MEGA 2560", { h: "middle", b: 30, k: 700, r: "#0b7285" });
  const pin = (px, py, ad, yer) => {
    const v = vurgu[ad];
    g += `<rect x="${px - 8}" y="${py - 8}" width="16" height="16" rx="3" fill="${v || "#fff"}" stroke="${v ? "#000" : "#868e96"}" stroke-width="${v ? 2.5 : 1.2}"/>`;
    if (yer === "a" || yer === "u") { const ty = yer === "a" ? py + 18 : py - 18; g += `<text x="${px}" y="${ty}" font-size="${v ? 15 : 11}" font-weight="${v ? 700 : 400}" fill="${v || "#868e96"}" text-anchor="${yer === "a" ? "end" : "end"}" transform="rotate(${yer === "a" ? -60 : 60} ${px} ${ty})" dominant-baseline="middle">${ad.replace(/_.*/, "")}</text>`; }
    else g += T(px + (yer === "s" ? -13 : 13), py, ad.replace(/_.*/, ""), { h: yer === "s" ? "end" : "start", b: v ? 15 : 10, k: v ? 700 : 400, r: v || "#868e96" });
  };
  let px = x + 130;
  ["SCL_u", "SDA_u", "AREF", "GND_u", "D13", "D12", "D11", "D10", "D9", "D8", 0, "D7", "D6", "D5", "D4", "D3", "D2", "D1", "D0", 0, "D14", "D15", "D16", "D17", "D18", "D19", "D20", "D21"].forEach(p => { if (p) pin(px, y + 18, p, "a"); px += p ? A : 12; });
  px = x + 300;
  ["IOREF", "RST", "3.3V", "5V", "GND", "GND_2", "VIN", 0, "A0", "A1", "A2", "A3", "A4", "A5", "A6", "A7", 0, "A8", "A9", "A10", "A11", "A12", "A13", "A14", "A15"].forEach(p => { if (p) pin(px, y + 312, p, "u"); px += p ? A : 12; });
  const s = [["5V_s", "5V_s2"]]; for (let i = 22; i < 54; i += 2) s.push(["D" + i, "D" + (i + 1)]); s.push(["GND_s", "GND_s2"]);
  s.forEach((c, i) => { const py = y + 24 + i * 16.6; pin(x + 1052, py, c[0], "s"); pin(x + 1072, py, c[1], "r"); });
  return g;
}

// Satır satır bağlantı: [kaynak, kaynak pini, modül pini, renk, not]
function baglanti(ad, baslik, moduller, notlar = []) {
  const W = 1240; let y = 110, g = T(W / 2, 48, baslik, { h: "middle", b: 34, k: 700 }); const vurgu = {};
  moduller.forEach(m => {
    const h = m.p.length * 56 + 24;
    g += K(720, y, 480, h, m.d || "#fff3d6") + T(1180, y + h / 2, "", {});
    g += `<text x="1168" y="${y + h / 2}" font-size="24" font-weight="700" text-anchor="middle" transform="rotate(90 1168 ${y + h / 2})" dominant-baseline="middle">${esc(m.ad)}</text>`;
    m.p.forEach((s, i) => {
      const py = y + 40 + i * 56, [kr, kad] = KAYNAK[s[0]]; const renk = R[s[3]] || s[3];
      const yazi = s[0] === "MEGA" ? s[1] : (s[1] || kad);
      g += K(40, py - 21, 330, 42, kr, kr, 8) + T(56, py, s[0] === "MEGA" ? "MEGA" : (s[1] ? kad : ""), { b: 17, r: "#fff" }) + T(354, py, yazi, { h: "end", b: s[0] === "MEGA" ? 24 : 18, k: 700, r: "#fff" });
      if (s[0] !== "BOS") g += C(`M372 ${py} H718`, renk, 7); else g += T(545, py, "bağlanmaz", { h: "middle", b: 17, r: "#868e96" });
      if (s[4]) g += K(545 - s[4].length * 4.8, py - 15, s[4].length * 9.6, 30, "#fff", renk, 6, 1.5) + T(545, py, s[4], { h: "middle", b: 16 });
      g += `<circle cx="732" cy="${py}" r="9" fill="${s[0] === "BOS" ? "#dee2e6" : renk}" stroke="#222" stroke-width="2"/>` + T(756, py, s[2], { b: 22, k: 700 });
      if (s[0] === "MEGA") vurgu[s[1].split(" ")[0]] = renk; if (s[0] === "BES") vurgu["5V"] = R.kirmizi; if (s[0] === "GND") vurgu["GND"] = "#222";
      if (s[0] === "PIL" && s[1] === "VIN") vurgu["VIN"] = R.kirmizi;
    });
    y += h + 26;
  });
  notlar.forEach(n => { g += K(40, y, 1160, 46, "#fff0f0", "#d62828", 8, 2) + T(58, y + 23, n, { b: 19, k: 600, r: "#a61e1e" }); y += 56; });
  if (Object.keys(vurgu).length) { g += T(W / 2, y + 22, "Bu pinlerin kart üzerindeki yeri (üstten bakış, USB solda)", { h: "middle", b: 19, r: "#495057" }); g += mega(60, y + 46, vurgu); y += 396; }
  return [ad, W, y + 20, g];
}

const D = [];
D.push(baglanti("02-motor-surucu", "L298N motor sürücü ve motorlar", [
  { ad: "L298N", d: "#e7f5e9", p: [["MEGA", "D5", "ENA", "sari"], ["MEGA", "D6", "IN1", "mavi"], ["MEGA", "D7", "IN2", "yesil"], ["MEGA", "D8", "IN3", "mor"], ["MEGA", "D9", "IN4", "turuncu"], ["MEGA", "D10", "ENB", "gri"], ["PIL", "", "+12V vidası", "kirmizi"], ["GND", "", "GND vidası", "siyah"], ["BOS", "", "+5V vidası", "gri"]] },
  { ad: "Motor çıkışı", d: "#e7f5e9", p: [["MOTOR", "SOL motor", "OUT1", "kirmizi"], ["MOTOR", "SOL motor", "OUT2", "siyah"], ["MOTOR", "SAĞ motor", "OUT3", "kirmizi"], ["MOTOR", "SAĞ motor", "OUT4", "siyah"]] }],
  ["ENA ve ENB üzerindeki jumper'ları ÇIKARIN. \"5V-EN\" jumper'ı TAKILI kalsın.", "ENA/ENB'de iki pim var: 5 V ölçülen pime dokunmayın, öbürüne Mega kablosunu takın.", "Teker ters dönerse kabloyu değiştirmeyin: ayarlar.h içinde SOL/SAG_MOTOR_TERS."]));
D.push(baglanti("03-enkoder", "Enkoderler (LM393 hız sensörü)", [
  { ad: "SOL enkoder", p: [["BES", "", "VCC", "kirmizi"], ["GND", "", "GND", "siyah"], ["MEGA", "D2", "DO (OUT)", "mavi"], ["BOS", "", "AO (varsa)", "gri"]] },
  { ad: "SAĞ enkoder", p: [["BES", "", "VCC", "kirmizi"], ["GND", "", "GND", "siyah"], ["MEGA", "D3", "DO (OUT)", "yesil"], ["BOS", "", "AO (varsa)", "gri"]] }],
  ["Her modülde DO ile GND arasına 100 nF kondansatör takın (parazit için).", "20 delikli disk, modülün U yuvasının ortasından sürtmeden geçmeli.", "Modüldeki pin sırası farklı olabilir: sıraya değil, üstündeki YAZIYA göre bağlayın."]));
D.push(baglanti("04-servo", "Forklift servosu (MG996R)", [
  { ad: "MG996R", p: [["MEGA", "D11", "Turuncu (sinyal)", "turuncu"], ["XL", "", "Kırmızı (+)", "kirmizi"], ["GND", "", "Kahverengi (−)", "kahve"]] }],
  ["Servoyu Mega'nın 5V pininden BESLEMEYİN, kart resetlenir.", "XL4015 çıkışına, servonun yakınına 1000 µF kondansatör (+ uç 5.0 V'a)."]));
D.push(baglanti("05-cizgi-sensoru", "Çizgi sensörleri (TCRT5000)", [
  { ad: "SOL sensör", p: [["BES", "", "VCC", "kirmizi"], ["GND", "", "GND", "siyah"], ["MEGA", "A0", "AO", "mavi"], ["BOS", "", "DO", "gri"]] },
  { ad: "SAĞ sensör", p: [["BES", "", "VCC", "kirmizi"], ["GND", "", "GND", "siyah"], ["MEGA", "A1", "AO", "yesil"], ["BOS", "", "DO", "gri"]] },
  { ad: "ARKA sensör", d: "#e7f5ff", p: [["BES", "", "VCC", "kirmizi"], ["GND", "", "GND", "siyah"], ["MEGA", "A2", "AO", "mor"], ["BOS", "", "DO", "gri"]] }],
  ["DO değil AO çıkışı kullanılır. Modüldeki ayar vidasıyla oynamanız gerekmez.", "Pin sırası farklı olabilir: modülün üstündeki YAZIYA göre bağlayın."]));
D.push(baglanti("06-ultrasonik", "Ultrasonik sensörler (HC-SR04)", [
  { ad: "SOL ön köşe", p: [["BES", "", "VCC", "kirmizi"], ["MEGA", "D22", "TRIG", "sari"], ["MEGA", "D23", "ECHO", "mavi"], ["GND", "", "GND", "siyah"]] },
  { ad: "SAĞ ön köşe", p: [["BES", "", "VCC", "kirmizi"], ["MEGA", "D24", "TRIG", "turuncu"], ["MEGA", "D25", "ECHO", "yesil"], ["GND", "", "GND", "siyah"]] },
  { ad: "ARKA (ortada)", d: "#e7f5ff", p: [["BES", "", "VCC", "kirmizi"], ["MEGA", "D26", "TRIG", "mor"], ["MEGA", "D27", "ECHO", "kahve"], ["GND", "", "GND", "siyah"]] }],
  ["Arka sensör geriye bakar: robot geri giderken çizgiye ve engele çarpmasın diye."]));
D.push(baglanti("07-kamera-jiroskop", "HuskyLens ve MPU6050 (aynı I2C hattı)", [
  { ad: "HuskyLens", d: "#e9ecff", p: [["MEGA", "D20 SDA", "T  (yeşil kablo)", "yesil"], ["MEGA", "D21 SCL", "R  (mavi kablo)", "mavi"], ["GND", "", "−  (siyah kablo)", "siyah"], ["LM", "", "+  (kırmızı kablo)", "kirmizi"]] },
  { ad: "MPU6050", d: "#e9ecff", p: [["BES", "", "VCC", "kirmizi"], ["GND", "", "GND", "siyah"], ["MEGA", "D21 SCL", "SCL", "mavi"], ["MEGA", "D20 SDA", "SDA", "yesil"], ["BOS", "", "XDA, XCL, AD0, INT", "gri"]] }],
  ["İki cihaz aynı D20 ve D21 pinlerini paylaşır: kabloları birleştirin (klemens/breadboard).", "LM2596'yı HuskyLens'i bağlamadan ÖNCE multimetreyle 5.0 V'a ayarlayın.", "MPU6050 yatay, sıkıca vidalı ve motorlardan uzak dursun."]));
(function () { // D1 mini: gerilim bölücülü özel çizim
  let g = T(620, 48, "Wemos D1 mini (telefon kumandası)", { h: "middle", b: 34, k: 700 });
  g += K(40, 110, 300, 400, "#e3f4f6", "#0b7285") + T(190, 140, "MEGA", { h: "middle", b: 26, k: 700, r: "#0b7285" });
  g += K(900, 110, 300, 400, "#efe9ff", "#5f3dc4") + T(1050, 140, "WEMOS D1 MINI", { h: "middle", b: 26, k: 700, r: "#5f3dc4" });
  const p = (x, y, s, h) => `<circle cx="${x}" cy="${y}" r="9" fill="#fff" stroke="#222" stroke-width="2.5"/>` + T(x + (h === "end" ? -20 : 20), y, s, { b: 23, k: 700, h });
  g += p(340, 220, "D18 (TX1)", "end") + p(340, 400, "D19 (RX1)", "end") + p(900, 220, "D5", "start") + p(900, 400, "D6", "start");
  g += C("M349 220 H470", R.mavi, 7) + K(470, 198, 120, 44, "#ffe8b3") + T(530, 220, "1 kΩ", { h: "middle", k: 700 }) + C("M590 220 H891", R.mavi, 7);
  g += `<circle cx="700" cy="220" r="8" fill="${R.mavi}"/>` + C("M700 220 V258", R.mavi, 7) + K(678, 258, 44, 74, "#ffe8b3") + T(700, 295, "2 kΩ", { h: "middle", b: 15, k: 700 }) + C("M700 332 V352", R.siyah, 7) + K(640, 352, 120, 32, "#222", "#222", 6) + T(700, 368, "GND", { h: "middle", b: 18, k: 700, r: "#fff" });
  g += C("M349 400 H620 M780 400 H891", R.yesil, 7) + C("M620 400 C640 440 760 440 780 400", R.yesil, 7) + T(450, 430, "doğrudan kablo", { h: "middle", b: 18, r: R.yesil });
  g += p(900, 460, "5V", "start") + p(1000, 510, "G (GND)", "start");
  g += C("M891 460 H830 V575 H700", R.kirmizi, 7) + K(440, 550, 260, 50, KAYNAK.LM[0], KAYNAK.LM[0], 8) + T(570, 575, "LM2596 çıkışı 5.0 V", { h: "middle", k: 700, r: "#fff" });
  g += C("M1000 519 V650 H700", R.siyah, 7) + K(440, 625, 260, 50, "#222", "#222", 8) + T(570, 650, "Ortak GND", { h: "middle", k: 700, r: "#fff" });
  ["1k ve 2k direnç şart: Mega 5 V verir, D1 mini 3.3 V ister. Dirençsiz bağlamayın.", "TX, RX'e gider: Mega D18 → D1 mini D5, D1 mini D6 → Mega D19."].forEach((n, i) => { g += K(40, 710 + i * 56, 1160, 46, "#fff0f0", "#d62828", 8, 2) + T(58, 733 + i * 56, n, { b: 19, k: 600, r: "#a61e1e" }); });
  g += T(620, 846, "Bu pinlerin kart üzerindeki yeri (üstten bakış, USB solda)", { h: "middle", b: 19, r: "#495057" }) + mega(60, 870, { D18: R.mavi, D19: R.yesil });
  D.push(["08-d1-mini", 1240, 1230, g]);
})();
(function () { // Güç
  let g = T(700, 48, "Güç bağlantısı", { h: "middle", b: 36, k: 700 });
  const kutu = (x, y, w, h, r, ...s) => K(x, y, w, h, r) + s.map((t, i) => T(x + w / 2, y + h / 2 + (i - (s.length - 1) / 2) * 28, t, { h: "middle", b: i ? 18 : 22, k: i ? 400 : 700 })).join("");
  g += C("M260 270 H310 M430 270 H480 M600 270 H660", R.kirmizi, 8) + C("M660 140 V620", R.kirmizi, 8);
  [140, 270, 430, 620].forEach(y => g += C(`M660 ${y} H740`, R.kirmizi, 8) + `<circle cx="660" cy="${y}" r="9" fill="${R.kirmizi}"/>`);
  g += kutu(30, 200, 230, 140, "#fff3bf", "2S pil yatağı", "7.4 V (dolu 8.4 V)", "+ 2S BMS") + kutu(310, 225, 120, 90, "#ffe3e3", "Sigorta", "5 A") + kutu(480, 225, 120, 90, "#e9ecef", "Anahtar", "ON / OFF");
  g += kutu(740, 95, 280, 90, "#d3f9d8", "L298N", "+12V vidası") + kutu(740, 225, 280, 90, "#d0ebff", "Arduino Mega", "VIN pini (DC jak DEĞİL)");
  g += kutu(740, 375, 280, 110, "#ffe8cc", "XL4015", "giriş IN+", "çıkış 5.0 V'a ayarlı") + kutu(740, 565, 280, 110, "#ffdeeb", "LM2596", "giriş IN+", "çıkış 5.0 V'a ayarlı");
  g += C("M1020 430 H1070 M1070 400 V465 M1070 400 H1110 M1070 465 H1110", R.turuncu, 8) + kutu(1110, 370, 260, 60, "#fff4e6", "MG996R kırmızı (+)") + kutu(1110, 438, 260, 60, "#fff4e6", "1000 µF (+)");
  g += C("M1020 620 H1070 M1070 570 V700 M1070 570 H1110 M1070 635 H1110 M1070 700 H1110", "#c2255c", 8) + kutu(1110, 540, 260, 60, "#fff0f6", "HuskyLens kırmızı (+)") + kutu(1110, 606, 260, 60, "#fff0f6", "D1 mini 5V") + kutu(1110, 672, 260, 60, "#fff0f6", "1000 µF (+)");
  g += C("M1020 270 H1110", R.kirmizi, 8) + kutu(1110, 215, 260, 110, "#e7f5ff", "Mega 5V pini", "enkoder, TCRT5000,", "HC-SR04, MPU6050");
  g += C("M40 800 H1360", R.siyah, 10) + T(700, 850, "ORTAK GND: hepsinin eksi ucu aynı noktada birleşir", { h: "middle", b: 24, k: 700 });
  [["Pil −", 80], ["L298N", 225], ["Mega", 360], ["XL4015 −", 500], ["LM2596 −", 655], ["Servo", 800], ["HuskyLens", 935], ["D1 mini", 1080], ["Sensörler", 1210], ["Kond. −", 1325]].forEach(([s, x]) => g += C(`M${x} 770 V800`, R.siyah, 6) + T(x, 754, s, { h: "middle", b: 17 }));
  ["Önce ölçün: pil yatağı 7-8.4 V vermeli. 14-16 V ölçerseniz piller 4S bağlıdır, devreye BAĞLAMAYIN.", "İki düşürücüyü de yüksüz hâlde, multimetreyle 5.0 V'a ayarlayın. Sonra servo, kamera ve D1 mini'yi bağlayın.", "Kondansatörün uzun bacağı +, çizgili tarafı − uçtur. Ters takılırsa patlar."].forEach((n, i) => g += K(40, 890 + i * 56, 1320, 46, "#fff0f0", "#d62828", 8, 2) + T(58, 913 + i * 56, n, { b: 20, k: 600, r: "#a61e1e" }));
  D.push(["01-guc", 1400, 1075, g]);
})();
(function () { // Genel bakış
  let g = T(700, 48, "Sistemin genel görünümü", { h: "middle", b: 36, k: 700 });
  g += K(520, 110, 360, 760, "#e3f4f6", "#0b7285", 18, 4) + T(700, 150, "ARDUINO MEGA 2560", { h: "middle", b: 28, k: 700, r: "#0b7285" });
  const s = (y, ad, alt, pin, sol, renk) => { const x = sol ? 40 : 1060; g += K(x, y, 300, 84, sol ? "#fff9db" : "#e7f5e9") + T(x + 150, y + 30, ad, { h: "middle", b: 22, k: 700 }) + T(x + 150, y + 60, alt, { h: "middle", b: 17, r: "#495057" }); g += sol ? C(`M340 ${y + 42} H518`, renk, 7) : C(`M882 ${y + 42} H1058`, renk, 7); g += T(sol ? 536 : 864, y + 42, pin, { h: sol ? "start" : "end", b: 20, k: 700 }); };
  s(190, "HuskyLens", "kamera (I2C)", "D20, D21", 1, R.yesil); s(300, "MPU6050", "jiroskop (I2C)", "D20, D21", 1, R.yesil); s(410, "TCRT5000 × 3", "çizgi: 2 önde, 1 arkada", "A0, A1, A2", 1, R.mavi); s(520, "HC-SR04 × 3", "2 önde, 1 arkada", "D22 - D27", 1, R.mor); s(630, "LM393 × 2", "enkoder", "D2, D3", 1, R.sari);
  s(190, "L298N + 2 motor", "sürüş", "D5 - D10", 0, R.turuncu); s(300, "MG996R", "çatal", "D11", 0, R.kirmizi); s(410, "Durum LED'i", "kart üstünde", "D13", 0, R.gri); s(520, "Wemos D1 mini", "telefon kumandası", "D18, D19", 0, R.mor);
  g += K(1060, 690, 300, 84, "#efe9ff", "#5f3dc4") + T(1210, 718, "iPhone", { h: "middle", b: 22, k: 700 }) + T(1210, 748, "Chrome: http://192.168.4.1", { h: "middle", b: 18 }) + C("M1210 612 V684", R.mor, 4, 'stroke-dasharray="4 14"') + T(1230, 648, "WiFi", { h: "start", b: 18, k: 700, r: R.mor });
  g += T(700, 800, "Kullanılmayan: D4, D12 (kamera", { h: "middle", b: 17, r: "#495057" }) + T(700, 824, "servosu için ayrıldı), D28-D53", { h: "middle", b: 17, r: "#495057" });
  D.push(["00-genel", 1400, 900, g]);
})();
(function () { // Yerleşim
  let g = T(700, 46, "Parçaların robot üzerindeki yeri", { h: "middle", b: 36, k: 700 });
  g += T(350, 100, "ÜSTTEN GÖRÜNÜŞ", { h: "middle", b: 24, k: 700 }) + T(350, 132, "ÖN (çatal tarafı)", { h: "middle", b: 18, r: "#495057" });
  g += K(225, 330, 250, 380, "#f1f3f5") + K(175, 420, 44, 140, "#343a40") + K(481, 420, 44, 140, "#343a40") + T(120, 490, "SOL", { h: "middle", b: 20, k: 700 }) + T(580, 490, "SAĞ", { h: "middle", b: 20, k: 700 });
  g += K(325, 190, 50, 140, "#ced4da") + T(350, 260, "çatal", { h: "middle", b: 15 }) + K(285, 165, 130, 130, "none", R.kirmizi, 4, 3) + T(350, 180, "kutu", { h: "middle", b: 15, r: R.kirmizi });
  g += `<g transform="rotate(-15 245 345)">${K(205, 325, 70, 34, "#d0ebff")}</g><g transform="rotate(15 455 345)">${K(425, 325, 70, 34, "#d0ebff")}</g>`;
  g += C("M225 320 L120 190 M225 320 L215 170", R.mavi, 2, 'stroke-dasharray="6 8"') + C("M475 320 L580 190 M475 320 L485 170", R.mavi, 2, 'stroke-dasharray="6 8"');
  g += `<circle cx="290" cy="385" r="12" fill="${R.yesil}"/><circle cx="410" cy="385" r="12" fill="${R.yesil}"/>` + C("M290 385 H410", R.yesil, 2, 'stroke-dasharray="5 6"') + T(350, 368, "~10 cm", { h: "middle", b: 15, r: R.yesil });
  g += K(315, 410, 70, 44, "#7b3fb5") + T(350, 432, "kamera", { h: "middle", b: 15, r: "#fff" }) + K(320, 470, 60, 40, "#5f3dc4") + T(350, 490, "MPU", { h: "middle", b: 15, r: "#fff" }) + K(265, 560, 170, 70, "#fff3bf") + T(350, 595, "piller (arkada)", { h: "middle", b: 17 }) + `<circle cx="285" cy="680" r="20" fill="#adb5bd" stroke="#343a40" stroke-width="3"/>` + T(260, 735, "sarhoş teker", { h: "middle", b: 17 });
  g += C("M197 770 V795 M503 770 V795 M197 782 H503", R.kirmizi, 3) + T(350, 808, "TEKER_ARASI_MM (tekerlerin orta çizgileri arası)", { h: "middle", b: 16, r: R.kirmizi, k: 700 });
  g += T(40, 345, "HC-SR04", { b: 17, k: 700, r: R.mavi }) + T(40, 367, "15° dışa", { b: 15, r: R.mavi }) + T(590, 345, "HC-SR04", { b: 17, k: 700, r: R.mavi }) + T(590, 385, "● TCRT5000", { b: 17, k: 700, r: R.yesil });
  g += `<circle cx="350" cy="645" r="12" fill="${R.yesil}"/>` + K(325, 705, 50, 28, "#d0ebff") + T(470, 646, "arka TCRT5000", { b: 16, k: 700, r: R.yesil }) + T(470, 720, "arka HC-SR04", { b: 16, k: 700, r: R.mavi });
  g += T(1050, 100, "YANDAN GÖRÜNÜŞ", { h: "middle", b: 24, k: 700 }) + C("M760 600 H1370", "#343a40", 4) + T(800, 630, "zemin", { b: 16 }) + T(1330, 132, "ÖN", { h: "end", b: 18, r: "#495057" });
  g += K(830, 470, 290, 60, "#f1f3f5") + `<circle cx="1000" cy="530" r="68" fill="#343a40"/><circle cx="1000" cy="530" r="14" fill="#fff"/><circle cx="860" cy="572" r="26" fill="#adb5bd" stroke="#343a40" stroke-width="3"/>` + K(840, 400, 110, 66, "#fff3bf") + T(895, 433, "piller", { h: "middle", b: 17 });
  g += K(1085, 250, 26, 220, "#dee2e6") + K(1070, 215, 64, 46, "#7b3fb5") + T(1102, 238, "kamera", { h: "middle", b: 14, r: "#fff" }) + C("M1134 245 L1360 330 M1134 250 L1290 560", "#7b3fb5", 2, 'stroke-dasharray="6 8"');
  g += K(1120, 560, 130, 16, "#868e96", "#343a40", 3) + K(1150, 430, 130, 130, "#ffe3e3", R.kirmizi, 4, 3) + T(1215, 485, "kutu", { h: "middle", b: 18, r: R.kirmizi }) + T(1370, 622, "çatal: yerden ~5 mm, yatay kalkmalı", { h: "end", b: 15, k: 700 });
  g += `<rect x="1096" y="576" width="16" height="16" fill="${R.yesil}"/>` + T(1090, 650, "TCRT5000: zeminden 3-8 mm", { h: "middle", b: 16, r: R.yesil, k: 700 }) + K(1108, 520, 22, 26, "#d0ebff") + T(1100, 680, "HC-SR04: yerden ~5 cm", { h: "middle", b: 16, r: R.mavi, k: 700 });
  g += C("M1050 238 V598", "#7b3fb5", 2) + T(1040, 330, "en az 15 cm", { h: "end", b: 17, k: 700, r: "#7b3fb5" });
  g += C("M1000 712 V736 M1104 712 V736 M1000 724 H1104", R.yesil, 3) + T(1052, 752, "CIZGI_ONDE_MM: teker ekseninden çizgi sensörüne", { h: "middle", b: 16, k: 700, r: R.yesil });
  D.push(["09-yerlesim", 1400, 840, g]);
})();
(function () { // Alan ve engel
  let g = T(700, 46, "Bırakma alanı, mavi kart, engel şeridi ve silindirler", { h: "middle", b: 36, k: 700 });
  g += T(340, 100, "ALAN (üstten)", { h: "middle", b: 24, k: 700 }) + K(140, 210, 400, 400, "#fff", "#111", 0, 16) + K(270, 176, 140, 18, R.mavi, R.mavi, 2) + T(340, 152, "mavi kart: arka kenarın ortasında", { h: "middle", b: 18, k: 700, r: R.mavi });
  [[198, "3"], [300, "2"], [402, "1"]].forEach(([x, n]) => g += K(x, 490, 80, 80, "#ffa8a8", R.kirmizi, 2) + T(x + 40, 530, n, { h: "middle", b: 26, k: 700 }));
  g += T(289, 470, "4 cm", { h: "middle", b: 15 }) + T(391, 470, "4 cm", { h: "middle", b: 15 }) + T(340, 400, "~50 × 50 cm, siyah bant", { h: "middle", b: 19 }) + T(340, 428, "kutular bu sırayla dizilir", { h: "middle", b: 17, r: "#495057" });
  g += C("M340 740 V640", R.yesil, 8) + `<path d="M340 622 L322 652 L358 652 Z" fill="${R.yesil}"/>` + T(340, 762, "robot hep ön kenardan, dik gelir", { h: "middle", b: 19, k: 700, r: R.yesil }) + T(340, 790, "ön kenarın önünde en az 1 m boşluk olsun, engele bakmasın", { h: "middle", b: 17, k: 700, r: "#a61e1e" }) + T(580, 602, "ön kenar", { b: 17 });
  g += T(1050, 90, "KART (önden)", { h: "middle", b: 24, k: 700 }) + K(930, 140, 240, 160, R.mavi, R.mavi, 4) + T(1050, 220, "MAT MAVİ", { h: "middle", b: 26, k: 700, r: "#fff" }) + K(1040, 300, 20, 150, "#868e96") + C("M800 450 H1330", "#343a40", 4) + C("M930 122 H1170", "#343a40", 2) + K(1012, 110, 76, 24, "#fff", "#fff") + T(1050, 122, "15 cm", { h: "middle", b: 17, k: 700 }) + T(1190, 220, "10 cm", { b: 18, k: 700 }) + C("M900 300 V450", "#343a40", 2) + T(890, 375, "13 cm (kutudan yüksek)", { h: "end", b: 17, k: 700 });
  g += K(1180, 325, 125, 125, "#ffa8a8", R.kirmizi, 2) + T(1242, 388, "kutu 10 cm", { h: "middle", b: 17 }) + T(1050, 478, "Arka yüzü mavi OLMASIN. Parlak karton kullanmayın.", { h: "middle", b: 18, k: 600, r: "#a61e1e" });
  g += T(1050, 560, "ENGEL (üstten)", { h: "middle", b: 24, k: 700 }) + K(800, 600, 500, 56, "#d9b38c", "#7a4a1f") + K(840, 616, 420, 24, R.yesil, R.yesil, 2) + T(1050, 628, "üstünde MAT YEŞİL şerit (isteğe bağlı)", { h: "middle", b: 17, k: 700, r: "#fff" });
  [800, 1300].forEach(x => g += `<circle cx="${x}" cy="628" r="34" fill="#ffd43b" stroke="#a37b00" stroke-width="3"/>`);
  g += T(1050, 700, "iki uçta SARI silindir (isteğe bağlı): çap ~8 cm, yükseklik 10 cm", { h: "middle", b: 17, k: 700 }) + T(1050, 740, "HuskyLens sırası: ID1 kutu, ID2 engel, ID3 mavi kart,", { h: "middle", b: 19, k: 700 }) + T(1050, 768, "ID4 farklı renkli kutu, ID5 sarı silindir", { h: "middle", b: 19, k: 700 });
  D.push(["10-alan-ve-engel", 1400, 820, g]);
})();
(function () { // Akış
  let g = T(700, 46, "Robot görevi nasıl yapıyor", { h: "middle", b: 36, k: 700 });
  const k = (x, y, a, b, r) => { g += K(x, y, 270, 96, r) + T(x + 135, y + 34, a, { h: "middle", b: 21, k: 700 }) + T(x + 135, y + 66, b, { h: "middle", b: 16, r: "#495057" }); };
  g += `<defs><marker id="o" viewBox="0 0 10 10" refX="8" refY="5" markerWidth="5" markerHeight="5" orient="auto"><path d="M0 0L10 5L0 10z" fill="#495057"/></marker></defs>`;
  const ok = p => g += C(p, "#495057", 5, 'marker-end="url(#o)"');
  ok("M310 158 H396"); ok("M670 158 H756"); ok("M1030 158 H1100 V290"); ok("M965 342 H674"); ok("M400 342 H314"); ok("M175 394 V476"); ok("M310 528 H396"); ok("M535 576 V640 H20 V158 H36"); ok("M670 528 H756");
  k(40, 110, "KUTU_ARA", "önüne bak, harita, sonra tara", "#fff9db"); k(400, 110, "KUTUYA_YAKLAS", "kamerayla ortala", "#fff9db"); k(760, 110, "KUTU_AL", "hizala, çatalı sok, kaldır", "#ffe8cc");
  k(965, 294, "ALAN_ARA", "şeridin karşısına geç", "#d0ebff"); k(400, 294, "ALANA_YAKLAS", "çizgiye kadar dümdüz", "#d0ebff"); k(40, 294, "ALAN_HIZALAN", "çizgiye dik dur, konumu sıfırla", "#d0ebff");
  k(40, 480, "Şerit tam mı?", "kartla ölç, gerekirse tekrar", "#f3f0ff"); k(400, 480, "KUTU_BIRAK", "indir, geri çekil", "#d3f9d8"); k(760, 480, "BITTI", "3 kutu ya da 10 dakika", "#e9ecef");
  g += T(535, 660, "sıradaki kutu", { h: "middle", b: 17 }) + T(713, 508, "3. kutu", { h: "middle", b: 16 });
  D.push(["11-akis", 1300, 690, g]);
})();

const tmp = fs.mkdtempSync(path.join(os.tmpdir(), "ciz-"));
const secilen = process.argv.slice(2), kok = process.getuid && process.getuid() === 0 ? ["--no-sandbox"] : [];
for (const [ad, w, h, g] of D) {
  if (secilen.length && !secilen.some(x => ad.startsWith(x))) continue;
  const html = path.join(tmp, ad + ".html");
  fs.writeFileSync(html, `<meta charset="utf-8"><style>body{margin:0}</style>` + svg(w, h, g));
  cp.spawnSync(CHROME, [...kok, "--headless=new", "--disable-gpu", "--hide-scrollbars", "--user-data-dir=" + path.join(tmp, "p"), `--window-size=${w},${h}`, "--screenshot=" + path.join(CIKTI, ad + ".png"), "file:///" + html.replace(/\\/g, "/")], { timeout: 40000 });
  console.log(ad, w + "x" + h, fs.existsSync(path.join(CIKTI, ad + ".png")));
}
