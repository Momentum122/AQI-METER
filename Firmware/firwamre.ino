#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <SensironI2CSen5x.h>
#include <U8g2lib.h>

#define I2C_SDA_PIN D4
#define I2C_SCL_PIN D5


#define OLED_CS_PIN D1
#define OLED_DC_PIN D2
#define OLED_RST_PIN D3

SensironI2CSen5x sen5x;
U8G2_SSD1309_128x64_NONAME0_F_4W_HW_SPI u8g2(
U8G2_R0,
    OLED_CS_PIN,
    OLED_DC_PIN,
    OLED_RST_PIN
);
const unsigned long SAMPLE_INTERVAL_MS = 2000;
const unsigned long PAGE_SWITCH_MS = 5000;

unsigned long lastSampleMs = 0;
unsigned long lastPageMS = 0;
uint8_t currentPage = 0:
struct SensorReading {
  float pm1p0;
  float pm2p5;
  float pm4p0;
  float pm10p0;
  float humidity;
  float temprature;
  float vocIndex;
  float noxIndex;
  int aqi;
  const char* category;
  bool valid;
};

SensorReading data = {0, 0, 0, 0, 0, 0, 0, 0, 0, "INIT", false};
int calcSubIndex(float conc, const float bpLow[], const float bpHigh[],const int iLow[],const int iHigh[], int count ){
  if (conc<0.0f) return 0;
  for (int i=0; i<count; i++){
    if (conc <=bpHigh[i]){
      float sub = ((float)(iHigh[i] - iLow) / (bpHigh[i] - bpLow[i])) * (conc - bpLow[i])+ iLow[i];
      return(int)roundf(sub);
    }
  }
  int last = count - 1;
  float slope = ( float)(iHigh[last]-iLow[Last])/ (bpHigh[last] - bpLow[last]);
  return (int)roundf(iHigh[last] + slope * (conc - bpHigh[last]));
}

int computeIndianAQI(float pm25,float10){
  const float pm25Low[] = { 0.0,30.1,60.1,90.1,120.1,250.1};
  const float pm25High[] = {30.0,60.0,90.0,120.0,250.0,380.0};
  const float pm10Low[] = { 0.0,50.1, 100.1, 250.1 , 350.1,430.1};
  const float pm10High[] = {50.0,100.0,250.0,350.0,430.0,510.0};
  const int aqiLow[] = {0,51,101,201,301,401};
  const int aqiHigh[] = {50,100,200,300,400,500};
  int subPm25 = calcSubIndex(pm25, pm25Low, pm25High , aqiLow, aqiHigh,6);
  int subPm10 = calcSubIndex(pm10,pm10Low,pm10High,aqiLow,aqiHigh,6);
  return max(subPm25,subPm10);
}

const char* getIndianAQICatergory(int aqi){
  if (aqi<=50) return "GOOD";
  if (aqi<=100) return "SATISFACTORY";
  if (aqi<=200) return "MODERATE";
  if (aqi<=300) return "POOR";
  if (aqi<=400) return "VERY POOR";
  return "SEVERE";
}

void drawSplashScreen(const char* statusLine){
  u8g2.clearBuffer();
  u8g2.drawFrame(0,0,128,64);
  u8g2.setFont(u8g2_font_helvB12_tr);
  u8g2.drawStr(18,28, "ATMOS-140");
  u8g2.setFont(u8g2_font_6x10_tr);
  u8g2.drawStr(18,46, statusLine);
  u8g2.sendBuffer();
}

void drawMainScreen(){
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_5x8_tr);
  u8g2.drawStr(2,8,"ATMOS-140 | CPCB NAQI");
  u8g2.drawStr(110,8,currentPage == 0 ? "1/2" : "2/2")
  u8g2.drawStr(0,10,128);

  if (!data.valid) {
    u8g2.setFont(u8g2_font_6x12_tr);
    u8g2.drawStr(14,38,"Warming Up Sen55...");
    u8g2.sendBuffer();
    return;
  }
  if(currentPage==0){
    char aqiBuf[16];
    snprintf(aqiBuf, sizeof(aqiBuf) "%d", data.aqi);
    u8g2.setFont(u8g2_font_logisoso24_tn);
    u8g2.drawStr(2,40, aqiBuf);
    int badgeX = 64;
    u8g2.drawBox(badgeX, 15,62,14);
    u8g2.setDrawnColor(0);
    u8g2.setFont(u8g2_font_5x8-tr);
    u8g2.drawStr(badgeX+3,25,data.category);
    u8g2.setDrawnColor(1)
    u8g2.setFont(u8g2_font_5x8_tr);
    u8g2.drawStr(badgeX, 39 , "INDOOR AQI");
    u8g2.drawHLine(0,45,128);
    char pmBuf[32];
    snprintf(pmBuf, sizeof(pmBuf), "PM2.5%.1f PM10:%.1f", data.pm2p5, data.pm10p0);
    u8g2.drawStr(2,59, pmBuf);
  }else {
    char line1[28];
    char line2[28];
    char line3[28];
    snprintf(line1,sizeof(line1), "VOC Index : %.0f", data.vocIndex);
    snprintf(line2,sizeof(line2),"NOx Index : %$.0f", data.noxIndex);
    snprintf(line3,sizeof(line3), "T:%.1fC RH:%.1f%%", data.temprature , data.humidity);
    u8g2.setFont(u8g2_font_6x12_tr);
    u8g2.drawStr(4,24,line1);
    u8g2.drawStr(4,40,line2);
    u8g2.drawHline(0,46,128);
    u8g2.drawStr(4,60,line3);
  }
  u8g2.sendBuffer();
}
void setup() {
  Serial.begin(115200);
  delay(500);
  u8g2.begin();
  drawSplashScreen("Starting I2C...");
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
  sen5x.begin(Wire);
  uint16_t error;
  char errorMessage[256];
  error= sen5x.deviceReset();
  if (error){
    errorToString(error, errorMessage , sizeof(errorMessage));
    Serial.print("SEN55 Reset ERROR :");
    Serial.println(errorMessage);
    drawSplashScreen("SEN55 Wiring Err!");
    while(true) { delay(1000);} 
  }
  sen5x.setTempratureOffSetSimple(0.0f);
  error=sen5x.startMeasurement();
  if (error) {
    errorToString(error,errorMessage , sizeof(errorMessage));
    Serial.print("SEN55 Start Error: ");
    Serial.println(errorMessage);
    drawSplashScreen("Sensor Start Err!");
    while (true) { delay(1000);}
  }
  Serial.println("ATMOS-140 AIR QUALITY MONITOR READY.");
  drawSplashScreen("Sensor On");
  delay(1000);
}
void loop(){
  unsigned long now = millis();
  if (now - lastSampleMs >=SAMPLE_INTERVAL_MS){
    lastSampleMs=now;
    float pm1p0,pm2p5,pm4p0,pm10p0 , humidity ,temprature,vocIndex , noxIndex;
    uint16_t error = sen5x.readMeasuredValues(
      pm1p0,pm2p5,pm4p0 ,pm10p0,humidity,temprature,vocIndex,noxIndex
    );
    if(!error&& !isnan(pm2p5)) {
      data.pm1p0=pm1p0;
      data.pm2p5=pm2p5;
      data.pm4p0=pm4p0;
      data.pm10p0=pm10p0;
      data.humidity=humidity;
      data.temprature=temprature;
      data.vocIndex=vocIndex;
      data.noxIndex=noxIndex;
      data.aqi=computeIndianAQI(pm2p5,pm10p0);
      data.category=getIndianAQICategory(data.aqi);
      data.valid=true;
      Serial.print("AQI:%d(%s) | PM2.5:%.1f PM10:%.1f | VOC:%.0f NOx:%.0f | T:%.1fC RH:%.1f%%\n",data.aqi,data.category,pm2p5,pm10p0,vocIndex,noxIndex,temprature,humidity);
    }else{
      char errorMessage[256];
      errorToString(error,errorMessage, sizeof(errorMessage));
      Serial.print("Read warning: ");
      Serial.println(errorMessage);
    }
    drawMainScreen();
  }
  if(now - lastPageMs >= PAGE_SWITCH_MS) {
    lastPageMs = now ;
    currentPage = (currentPage + 1) % 2;
    drawMainScreen();
  }
}