#define PH_PIN 34
#define PUMP_OUT 26
#define PUMP_IN 27

// ค่าเหล่านี้ต้องปรับเทียบกับ pH Sensor จริงก่อนใช้งาน
float PH_SLOPE = 1.0;
float PH_OFFSET = 0.0;

float readPH() {
int sensorValue = 0;

// อ่านค่าเฉลี่ย 10 ครั้ง
for (int i = 0; i < 10; i++) {
sensorValue += analogRead(PH_PIN);
delay(20);
}

float average = sensorValue / 10.0;
float voltage = average * 3.3 / 4095.0;

float pH = PH_SLOPE * voltage + PH_OFFSET;

return pH;
}

void setup() {
Serial.begin(115200);

pinMode(PUMP_OUT, OUTPUT);
pinMode(PUMP_IN, OUTPUT);

// ปิดปั๊มเมื่อเริ่มต้น
digitalWrite(PUMP_OUT, HIGH);
digitalWrite(PUMP_IN, HIGH);
}

void loop() {
float pH = readPH();

Serial.print("ค่า pH = ");
Serial.println(pH);

if (pH > 7.5 || pH < 6.0) {

Serial.println("ค่า pH อยู่นอกช่วงที่กำหนด");

// ปั๊มตัวที่ 1 สูบน้ำออก
digitalWrite(PUMP_OUT, LOW);
delay(5000);
digitalWrite(PUMP_OUT, HIGH);

delay(1000);

// ปั๊มตัวที่ 2 ปล่อยน้ำเข้า
digitalWrite(PUMP_IN, LOW);
delay(5000);
digitalWrite(PUMP_IN, HIGH);

Serial.println("เสร็จสิ้นการเปลี่ยนถ่ายน้ำ");

} else {

Serial.println("ค่า pH อยู่ในช่วงที่กำหนด");

digitalWrite(PUMP_OUT, HIGH);
digitalWrite(PUMP_IN, HIGH);
}

delay(2000);
}
