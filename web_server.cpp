#include "web_server.h"
#include "config.h"
#include "persistence.h"
#include "wifi_manager.h"
#include <WebServer.h>

static WebServer server(80);
static Settings* pSettings;
static int* pMoisture;
static int* pRawValue;
static unsigned long* pDsWindowEnd;

static const char PAGE_HTML[] PROGMEM = R"rawhtml(
<!DOCTYPE html><html lang="pt-BR"><head><meta charset="UTF-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>MUS</title><style>
:root{--b:#f5f5f5;--c:#fff;--d:#ddd;--t:#222;--s:#666;--ib:#f0f0f0;--ic:#ccc;--a:#00a884;--aa:#008f6f;--ob:#00a88422;--eb:#e1705522;--e:#d63031}
@media(prefers-color-scheme:dark){:root{--b:#1a1a2e;--c:#16213e;--d:#0f3460;--t:#e0e0e0;--s:#888;--ib:#0a0a23;--ic:#0f3460;--a:#00d4aa;--aa:#00b894;--ob:#00b89433;--eb:#e1705533;--e:#e17055}}
*{box-sizing:border-box;margin:0;padding:0}body{font-family:system-ui,sans-serif;background:var(--b);color:var(--t);padding:16px;max-width:480px;margin:0 auto}
h1{text-align:center;color:var(--a);font-size:1.4rem;margin-bottom:8px}h2{font-size:1rem;color:var(--a);margin-bottom:8px}
.c{background:var(--c);border-radius:12px;padding:16px;margin-bottom:12px;border:1px solid var(--d)}
.m{text-align:center;font-size:3rem;font-weight:bold;color:var(--a)}.m small{font-size:1rem;color:var(--s)}
label{display:block;font-size:.85rem;color:var(--s);margin:8px 0 4px}
input[type=text],input[type=password],input[type=number]{width:100%;padding:10px;border:1px solid var(--ic);border-radius:8px;background:var(--ib);color:var(--t);font-size:1rem}
button{width:100%;padding:12px;border:none;border-radius:8px;background:var(--a);color:#fff;font-weight:bold;font-size:1rem;cursor:pointer;margin-top:12px}button:active{background:var(--aa)}
.st{text-align:center;padding:8px;border-radius:8px;margin-top:8px;display:none}.ok{background:var(--ob);color:var(--a);display:block}.er{background:var(--eb);color:var(--e);display:block}
.dp{position:relative;overflow:hidden;transition:border-color .3s}.dp.pulse{border-color:var(--a);animation:glow 1s ease-in-out 5}
@keyframes glow{0%,100%{box-shadow:0 0 0 0 transparent}50%{box-shadow:0 0 18px 2px var(--a)}}
.dh{display:flex;align-items:center;justify-content:space-between}
.ds{font-size:.8rem;padding:3px 10px;border-radius:20px;font-weight:bold}.ds.on{background:var(--ob);color:var(--a)}.ds.off{background:var(--eb);color:var(--e)}
.di{text-align:center;margin:12px 0;font-size:.85rem;color:var(--s)}.dc{font-size:1.5rem;font-weight:bold;color:var(--a);text-align:center;margin:8px 0}
.tr{display:flex;align-items:center;justify-content:space-between;margin-top:12px}
.sw{position:relative;width:52px;height:28px;flex-shrink:0}.sw input{opacity:0;width:0;height:0}
.sl{position:absolute;inset:0;background:var(--ic);border-radius:28px;cursor:pointer;transition:.3s}.sl:before{content:"";position:absolute;height:22px;width:22px;left:3px;bottom:3px;background:#fff;border-radius:50%;transition:.3s}
input:checked+.sl{background:var(--a)}input:checked+.sl:before{transform:translateX(24px)}
.cb{flex:1;text-align:center;padding:10px;border-radius:8px;background:var(--ib);border:1px solid var(--ic)}
</style></head><body>
<h1>Monitor de Umidade</h1>
<div class="c"><div class="m" id="m">--<small> %</small></div><div style="text-align:center;color:var(--s);font-size:.85rem">Umidade do Solo</div></div>
<div class="c dp" id="dsC"><div class="dh"><h2>Deep Sleep</h2><span class="ds off" id="dsS">Offline</span></div>
<div class="di" id="dsI">Verificando...</div><div class="dc" id="dsD" style="display:none"></div>
<div class="tr"><span style="font-size:.9rem">Modo bateria</span><label class="sw"><input type="checkbox" id="dsT" {{DS_CHECKED}} disabled><span class="sl"></span></label></div></div>
<form id="f" method="POST" action="/save">
<div class="c"><h2>WiFi</h2><label>SSID</label><input type="text" name="ssid" maxlength="32" value="{{SSID}}"><label>Senha</label><input type="password" name="wpass" maxlength="64" value="{{WPASS}}"></div>
<div class="c"><h2>Sensor</h2><label>Limiar de alerta (%)</label><input type="number" name="thresh" min="0" max="100" value="{{THRESH}}"></div>
<div class="c"><h2>Calibracao</h2><div style="text-align:center;margin-bottom:12px"><div style="color:var(--s);font-size:.85rem">Valor ADC (bruto)</div><div id="raw" style="font-size:2rem;font-weight:bold;color:var(--a)">--</div></div>
<div style="display:flex;gap:8px"><div class="cb"><div style="font-size:.75rem;color:var(--s)">Seco</div><div id="dv" style="font-size:1.3rem;font-weight:bold">{{DRY}}</div><input type="hidden" name="dryval" id="di" value="{{DRY}}">
<button type="button" id="bD" style="margin-top:6px;padding:8px;font-size:.85rem;background:var(--e)">Capturar</button></div>
<div class="cb"><div style="font-size:.75rem;color:var(--s)">Molhado</div><div id="wv" style="font-size:1.3rem;font-weight:bold">{{WET}}</div><input type="hidden" name="wetval" id="wi" value="{{WET}}">
<button type="button" id="bW" style="margin-top:6px;padding:8px;font-size:.85rem;background:#2196F3">Capturar</button></div></div>
<div style="margin-top:8px;font-size:.75rem;color:var(--s);text-align:center">Sensor no ar = Capturar Seco. Na agua = Capturar Molhado.</div></div>
<div class="c"><h2>ThingSpeak</h2><label>API Key</label><input type="text" name="tskey" maxlength="32" value="{{TSKEY}}"></div>
<div class="c"><h2>E-mail (Gmail)</h2><label>Remetente</label><input type="text" name="efrom" maxlength="64" value="{{EFROM}}"><label>Senha de app</label><input type="password" name="epass" maxlength="64" value="{{EPASS}}"><label>Destinatario</label><input type="text" name="eto" maxlength="64" value="{{ETO}}"><label>Intervalo entre alertas (min)</label><input type="number" name="eint" min="1" max="10080" value="{{EINT}}"></div>
<button type="submit">Salvar</button><div class="st" id="st"></div></form>
<script>
var R=0,W=1,T=null,V=0;
function $(i){return document.getElementById(i)}
setInterval(function(){fetch('/moisture').then(function(r){return r.text()}).then(function(v){$('m').innerHTML=v+'<small> %</small>'}).catch(function(){});fetch('/raw').then(function(r){return r.text()}).then(function(v){R=parseInt(v);$('raw').textContent=v}).catch(function(){});fetch('/ds-status').then(function(r){return r.json()}).then(function(d){var t=$('dsT'),k=$('dsC');t.checked=d.enabled;t.disabled=false;$('dsS').className='ds on';$('dsS').textContent='Online';if(d.ap){$('dsI').textContent='Modo AP — deep sleep desativado.';$('dsD').style.display='none';k.classList.remove('pulse')}else if(W&&d.enabled){W=0;k.classList.remove('pulse');void k.offsetWidth;k.classList.add('pulse');$('dsI').textContent='Acordou! Configure antes que durma.';V=d.window;$('dsD').style.display='block';$('dsD').textContent=V+'s';$('dsD').style.color='var(--a)';clearInterval(T);T=setInterval(function(){V--;if(V<0){clearInterval(T);return}$('dsD').textContent=V+'s';$('dsD').style.color=V<=3?'var(--e)':'var(--a)'},1000)}else if(W){W=0;$('dsI').textContent='Online — deep sleep desativado.';$('dsD').style.display='none'}}).catch(function(){if(!W){W=1;clearInterval(T);$('dsC').classList.remove('pulse');$('dsS').className='ds off';$('dsS').textContent='Offline';$('dsI').textContent='Dormindo. Aguardando retorno...';$('dsD').style.display='none';$('dsT').disabled=true}})},2000);
$('bD').onclick=function(){if(R>0){$('dv').textContent=R;$('di').value=R}};
$('bW').onclick=function(){if(R>0){$('wv').textContent=R;$('wi').value=R}};
$('dsT').onchange=function(){fetch('/ds-toggle',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'enabled='+(this.checked?'1':'0')}).catch(function(){})};
$('f').onsubmit=function(e){e.preventDefault();fetch('/save',{method:'POST',body:new URLSearchParams(new FormData(this))}).then(function(r){var s=$('st');if(r.ok){s.className='st ok';s.textContent='Salvo! Reiniciando...'}else{s.className='st er';s.textContent='Erro'}})};
</script></body></html>
)rawhtml";

static String buildPage() {
    String html = FPSTR(PAGE_HTML);
    html.replace("{{SSID}}", pSettings->wifiSsid);
    html.replace("{{WPASS}}", pSettings->wifiPass);
    html.replace("{{THRESH}}", String(pSettings->alertThreshold));
    html.replace("{{TSKEY}}", pSettings->thingspeakKey);
    html.replace("{{EFROM}}", pSettings->emailFrom);
    html.replace("{{EPASS}}", pSettings->emailPass);
    html.replace("{{ETO}}", pSettings->emailTo);
    html.replace("{{EINT}}", String(pSettings->emailIntervalMin));
    html.replace("{{DRY}}", String(pSettings->dryValue));
    html.replace("{{WET}}", String(pSettings->wetValue));
    html.replace("{{DS_CHECKED}}", pSettings->deepSleepEnabled ? "checked" : "");
    return html;
}

static void handleRoot() {
    server.send(200, "text/html", buildPage());
}

static void handleMoisture() {
    server.send(200, "text/plain", String(*pMoisture));
}

static void handleRaw() {
    server.send(200, "text/plain", String(*pRawValue));
}

static void handleDsStatus() {
    unsigned long now = millis();
    int remaining = 0;
    if (*pDsWindowEnd > now) {
        remaining = (*pDsWindowEnd - now) / 1000;
    }
    String json = "{\"enabled\":";
    json += pSettings->deepSleepEnabled ? "true" : "false";
    json += ",\"window\":";
    json += String(remaining);
    json += ",\"ap\":";
    json += wifiIsAP() ? "true" : "false";
    json += "}";
    server.send(200, "application/json", json);
}

static void handleDsToggle() {
    if (server.hasArg("enabled")) {
        pSettings->deepSleepEnabled = server.arg("enabled") == "1";
        saveSettings(*pSettings);
    }
    server.send(200, "text/plain", "OK");
}

static void handleSave() {
    if (server.hasArg("ssid"))  { strncpy(pSettings->wifiSsid,      server.arg("ssid").c_str(),   32); pSettings->wifiSsid[32]      = '\0'; }
    if (server.hasArg("wpass")) { strncpy(pSettings->wifiPass,       server.arg("wpass").c_str(),  64); pSettings->wifiPass[64]      = '\0'; }
    if (server.hasArg("thresh")) pSettings->alertThreshold = server.arg("thresh").toInt();
    if (server.hasArg("tskey")) { strncpy(pSettings->thingspeakKey,  server.arg("tskey").c_str(),  32); pSettings->thingspeakKey[32] = '\0'; }
    if (server.hasArg("efrom")) { strncpy(pSettings->emailFrom,      server.arg("efrom").c_str(),  64); pSettings->emailFrom[64]     = '\0'; }
    if (server.hasArg("epass")) { strncpy(pSettings->emailPass,      server.arg("epass").c_str(),  64); pSettings->emailPass[64]     = '\0'; }
    if (server.hasArg("eto"))   { strncpy(pSettings->emailTo,        server.arg("eto").c_str(),    64); pSettings->emailTo[64]       = '\0'; }
    if (server.hasArg("eint"))   pSettings->emailIntervalMin = max(1, (int)server.arg("eint").toInt());
    if (server.hasArg("dryval")) pSettings->dryValue = server.arg("dryval").toInt();
    if (server.hasArg("wetval")) pSettings->wetValue = server.arg("wetval").toInt();

    saveSettings(*pSettings);
    server.send(200, "text/plain", "OK");

    delay(1000);
    ESP.restart();
}

void webServerInit(Settings& settings, int& currentMoisture, int& currentRaw, unsigned long& dsWindowEnd) {
    pSettings = &settings;
    pMoisture = &currentMoisture;
    pRawValue = &currentRaw;
    pDsWindowEnd = &dsWindowEnd;

    server.on("/", handleRoot);
    server.on("/moisture", handleMoisture);
    server.on("/raw", handleRaw);
    server.on("/ds-status", handleDsStatus);
    server.on("/ds-toggle", HTTP_POST, handleDsToggle);
    server.on("/save", HTTP_POST, handleSave);

    server.onNotFound([]() {
        server.sendHeader("Location", "/", true);
        server.send(302, "text/plain", "");
    });

    server.begin();
    Serial.println("Servidor web iniciado na porta 80");
}

void webServerHandle() {
    server.handleClient();
}
