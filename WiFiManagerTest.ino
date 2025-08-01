#include <DNSServer.h>
#include <ESP8266WebServer.h>
#include <ESP8266WiFi.h>
#include <ESP8266mDNS.h>
#include <WiFiManager.h>

ESP8266WebServer server(8080);
static const char* hostAddress = "sample";

static const char* cpResponse200 =
  "<HTML>"
  "<BODY "
  "style='background-color:#ffffde;font-family:sans-serif;font-size:40px;"
  "'>"
  "CONTROL WEB<br/><br/>"
  "<a href=/cmd?CMD=dummy>DUMMY</a><br/>"
  "</BODY>"
  "</HTML>"
  "\r\n";

// http://sample.local:8080/cmd?CMD=XXXXX で操作
void WebCommand() {
  String cmd = server.arg("CMD");
  if (cmd == "dummy") {
    // hogehoge...
  } else if (cmd == "reset") {  // 　resetコマンドでWiFi再設定
    WiFiManager wifiManager;
    delay(1000);
    Serial.println("");
    Serial.println("WiFi Reset !");
    Serial.println("");
    wifiManager.resetSettings();
    delay(3000);
    ESP.reset();
  }
  server.send(200, "text/html", cpResponse200);
}

void setup() {
  // シリアル初期化
  Serial.begin(115200);
  Serial.println("");

  // WiFiManagerの初期化
  WiFiManager wifiManager;
  wifiManager.setBreakAfterConfig(true);
  if (!wifiManager.autoConnect("AutoConnectAP", "password")) {
    Serial.println(
      "failed to connect, we should reset as see if it connects");
    delay(3000);
    ESP.reset();
    delay(5000);
  }
  Serial.println("");
  Serial.println("WiFi Connected.");
  Serial.print("SSID: ");
  Serial.println(WiFi.SSID());
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
  Serial.println("");
  Serial.println("");

  // mDNS応答の設定
  if (!MDNS.begin(hostAddress)) {
    Serial.println("Error setting up MDNS responder!");
    while (1) {
      delay(1000);
    }
  }
  Serial.println("mDNS responder started");
  Serial.println("");

  // Webサーバーのスタート
  server.on("/cmd", WebCommand);
  server.begin();

  // MDNS-SDへのサービス追加
  MDNS.addService("http", "tcp", 8080);
}

void loop() {
  // 常に実行
  MDNS.update();
  server.handleClient();
}