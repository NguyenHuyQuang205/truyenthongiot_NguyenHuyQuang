#include <WiFi.h>             // THƯ VIỆN DÀNH RIÊNG CHO ESP32
#include <PubSubClient.h>
#include <ArduinoJson.h>

/* ====== CẤU HÌNH (SINH VIÊN ĐIỀN THÔNG TIN VÀO ĐÂY) ====== */

const char* ssid = "Quang Ramboo";      // <--- Điền tên Wifi
const char* password = "33333333";     // <--- Điền mật khẩu Wifi

// IP của máy tính chạy Home Assistant (Dùng lệnh ipconfig trên máy tính để xem)
const char* mqtt_server = "172.20.10.4";  // <--- Điền IP máy tính
const int mqtt_port = 1883;

// Tài khoản MQTT (Tạo trong Home Assistant)
const char* mqtt_user = "mqtt-user";        // <--- Điền User MQTT
const char* mqtt_pass = "1234";        // <--- Điền Pass MQTT

// Thông tin sinh viên để tạo Topic riêng biệt
const char* student_id = "10123266";    // <--- Điền Mã SV
// Topic sẽ có dạng: iot/lab1/MASV/sensor
String topic_String = String("iot/lab1/") + "10123266" + "/sensor";

/* ========================================================== */

WiFiClient espClient;
PubSubClient client(espClient);

void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Dang ket noi Wifi: ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("Da ket noi Wifi!");
  Serial.print("Dia chi IP cua ESP32: ");
  Serial.println(WiFi.localIP());
}

void reconnect() {
  // Lặp lại cho đến khi kết nối được
  while (!client.connected()) {
    Serial.print("Dang ket noi MQTT...");
    
    // Tạo Client ID ngẫu nhiên để không bị trùng
    String clientId = "ESP32Client-";
    clientId += String(random(0xffff), HEX);

    // Thử kết nối
    if (client.connect(clientId.c_str(), mqtt_user, mqtt_pass)) {
      Serial.println("Thanh cong!");
    } else {
      Serial.print("That bai, ma loi rc=");
      Serial.print(client.state());
      Serial.println(" thu lai sau 5 giay");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  // --- TẠO DỮ LIỆU JSON GIẢ LẬP ---
  StaticJsonDocument<200> doc;
  
  // Tạo nhiệt độ ngẫu nhiên từ 25.0 đến 35.0
  float temp = random(250, 350) / 10.0;
  // Tạo độ ẩm ngẫu nhiên từ 40.0 đến 80.0
  float hum = random(400, 800) / 10.0;

  doc["temp"] = temp;
  doc["hum"] = hum;

  char payload[128];
  serializeJson(doc, payload); // Đóng gói JSON vào biến payload

  // --- GỬI DỮ LIỆU (PUBLISH) ---
  Serial.print("Dang gui tin nhan den topic: ");
  Serial.println(topic_String);
  Serial.print("Noi dung: ");
  Serial.println(payload);
  
  // Lệnh gửi tin quan trọng nhất
  client.publish(topic_String.c_str(), payload);

  delay(5000); // Đợi 5 giây trước khi gửi gói tiếp theo
}