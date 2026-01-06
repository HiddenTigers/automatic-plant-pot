#include <Arduino.h>
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <AsyncElegantOTA.h>
#include <AsyncTCP.h>
#include "SPIFFS.h"
#include <ArduinoJson.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <FastLED.h>
#include "Adafruit_VL53L0X.h"



#define LED_PINDATA     23
#define NUM_LEDS    35

CRGB leds[NUM_LEDS];

// Create AsyncWebServer object on port 80
AsyncWebServer server(80);

// Search for parameter in HTTP POST request
const char* PARAM_INPUT_1 = "ssid";
const char* PARAM_INPUT_2 = "pass";
const char* PARAM_INPUT_3 = "ip";
const char* PARAM_INPUT_4 = "gateway";
const char* PARAM_INPUT_5 = "apisecret";


//Variables to save values from HTML form
String ssid;
String pass;
String ip;
String gateway;
String apisecret;
String motor;
String light;
String highT;
String lowT;
String autowater2;
String redv;
String bluev;
String greenv;


// File paths to save input values permanently
const char* ssidPath = "/ssid.txt";
const char* passPath = "/pass.txt";
const char* ipPath = "/ip.txt";
const char* gatewayPath = "/gateway.txt";
const char* apisecretPath = "/apisecret.txt";
const char* lightPath = "/light.txt";
const char* motorPath = "/motor.txt";

const char* HthresholdPath = "/Hthreshold.txt";
const char* LthresholdPath = "/Lthreshold.txt";

const char* autowaterPath = "/autowater.txt";

const char* rpath = "/rpath.txt";
const char* gpath = "/gpath.txt";
const char* bpath = "/bpath.txt";

IPAddress localIP;
//IPAddress localIP(192, 168, 1, 200); // hardcoded

// Set your Gateway IP address
IPAddress localGateway;
//IPAddress localGateway(192, 168, 1, 1); //hardcoded
IPAddress subnet(255, 255, 0, 0);

Adafruit_VL53L0X lox = Adafruit_VL53L0X();

// Timer variables
unsigned long previousMillis = 0;
const long interval = 10000;  // interval to wait for Wi-Fi connection (milliseconds)

int LDR_Val = 0;
int ldrsensor =34;
int lightPin = 27;
int motorPin = 26;
int smpin = 39;
int wlpower = 18;
int wlsignal = 36;
int smpower = 23;
const int oneWireBus = 32;   
OneWire oneWire(oneWireBus);
DallasTemperature   tempsensors(&oneWire);

bool lightStatus;
bool motorStatus;

void initSPIFFS() {
  if (!SPIFFS.begin(true)) {
    Serial.println("An error has occurred while mounting SPIFFS");
  }
  Serial.println("SPIFFS mounted successfully");
}



// Read File from SPIFFS
String readFile(fs::FS &fs, const char * path){
  //Serial.printf("Reading file: %s\r\n", path);

  File file = fs.open(path);
  if(!file || file.isDirectory()){
    Serial.println("- failed to open file for reading");
    Serial.println(path);
    return String();
  }
  
  String fileContent;
  while(file.available()){
    fileContent = file.readStringUntil('\n');
    break;     
  }
  return fileContent;
}

// Write file to SPIFFS
void writeFile(fs::FS &fs, const char * path, const char * message){
  //Serial.printf("Writing file: %s\r\n", path);

  File file = fs.open(path, FILE_WRITE);
  if(!file){
    Serial.println("- failed to open file for writing");
    Serial.println(path);
    return;
  }
  if(file.print(message)){
    //Serial.println("- file written");
  } else {
    Serial.println("- write failed");
  }
}

// Initialize WiFi
bool initWiFi() {
  if(ssid=="" || ip==""){
    Serial.println("Undefined SSID or IP address.");
    return false;
  }

  WiFi.mode(WIFI_STA);
  localIP.fromString(ip.c_str());
  localGateway.fromString(gateway.c_str());


  if (!WiFi.config(localIP, localGateway, subnet)){
    Serial.println("STA Failed to configure");
    return false;
  }
  WiFi.begin(ssid.c_str(), pass.c_str());
  Serial.println("Connecting to WiFi...");

  unsigned long currentMillis = millis();
  previousMillis = currentMillis;

  while(WiFi.status() != WL_CONNECTED) {
    currentMillis = millis();
    if (currentMillis - previousMillis >= interval) {
      Serial.println("Failed to connect.");
      return false;
    }
  }

  Serial.println(WiFi.localIP());
  return true;
}



String GetBodyContent(uint8_t *data, size_t len)
{
  String content = "";
  for (size_t i = 0; i < len; i++) {
    content .concat((char)data[i]);
  }
  return content;
}

//Check API Request Header
bool checkHeader(AsyncWebServerRequest *req)
{
  bool retval = false;
  //Serial.println("Checking Header");
  if(req->hasHeader("API_Key")){
    //Serial.println("Has API Key");
    AsyncWebHeader* h = req->getHeader("API_key");
    //Serial.println(h->value().c_str());
    
    String correctKey = readFile (SPIFFS, apisecretPath);
    //Serial.println("Correct Key");
    //Serial.println(correctKey);
    if (strcmp(h->value().c_str(),correctKey.c_str()) == 0){
        //Serial.println("Key matched");
        retval = true;
      }
  }
  return retval;
}


void getLightInt(AsyncWebServerRequest *request)
{
    if(!checkHeader(request))
   {
     request->send(401);
     return;
   }

   AsyncResponseStream *response = request->beginResponseStream("application/json");
   StaticJsonDocument<300> jsonDoc;
   LDR_Val = analogRead(ldrsensor);   /*Analog read LDR value*/
   Serial.print("LDR Output Value: ");
   Serial.println(LDR_Val);   /*Display LDR Output Val on serial monitor*/
   
   jsonDoc["lightint"] = LDR_Val;
   
   serializeJson(jsonDoc, *response);
   
   request->send(response);
}

void getTemperature(AsyncWebServerRequest *request)
{
    if(!checkHeader(request))
   {
     request->send(401);
     return;
   }
  
   AsyncResponseStream *response = request->beginResponseStream("application/json");
   StaticJsonDocument<300> jsonDoc;
   Serial.print("temperature bit");
   tempsensors.requestTemperatures(); 
   float temperatureC = tempsensors.getTempCByIndex(0);
   float temperatureF = tempsensors.getTempFByIndex(0);
   Serial.print(temperatureC);
   Serial.println("ºC");
   Serial.print(temperatureF);
   Serial.println("ºF");
   
   jsonDoc["temperatureC"] = temperatureC;
   jsonDoc["temperatureF"] = temperatureF;
   
   serializeJson(jsonDoc, *response);

   request->send(response);
}

void getSoilMoisture(AsyncWebServerRequest *request)
{
   if(!checkHeader(request))
   {
     request->send(401);
     return;
   }
  
   AsyncResponseStream *response = request->beginResponseStream("application/json");
   StaticJsonDocument<300> jsonDoc;
   Serial.println("soil bit");

//   digitalWrite(smpower, HIGH);  // turn the sensor ON
//   delay(100);  
   
   int valuel = analogRead(smpin);
   Serial.println(valuel);
   valuel = 100-((valuel*100L)/4095);
   //digitalWrite(smpower, LOW);
   
   Serial.print("Moisture value: ");
   Serial.println(valuel);

   
   jsonDoc["soilmoisture"] = valuel;
   
   serializeJson(jsonDoc, *response);
   request->send(response);
}

void getWaterLevel(AsyncWebServerRequest *request)
{
   if(!checkHeader(request))
   {
     request->send(401);
     return;
   }
   AsyncResponseStream *response = request->beginResponseStream("application/json");
   StaticJsonDocument<300> jsonDoc;
   Serial.println("water level bit");
   digitalWrite(wlpower, HIGH);  // turn the sensor ON
   delay(10);  
   
   int wlvalue = analogRead(wlsignal);
   digitalWrite(wlpower, LOW);
   
   Serial.print("The water sensor value: ");
   Serial.println(wlvalue);

   
   jsonDoc["waterlevel"] = wlvalue;
   jsonDoc["waterlevel2"] = getVL53L0XDistance();
   
   serializeJson(jsonDoc, *response);
   
   request->send(response);
}

void getLight(AsyncWebServerRequest *request)
{
   if(!checkHeader(request))
   {
     request->send(401);
     return;
   }
  
   AsyncResponseStream *response = request->beginResponseStream("application/json");
   StaticJsonDocument<300> jsonDoc;
   Serial.println("get light bit"); 
   
   String lightvalue = readFile (SPIFFS, lightPath);

   jsonDoc["lightstatus"] = lightvalue;
   
   serializeJson(jsonDoc, *response);
   
   request->send(response);
}


void getMotor(AsyncWebServerRequest *request)
{
   if(!checkHeader(request))
   {
     request->send(401);
     return;
   }
  
   AsyncResponseStream *response = request->beginResponseStream("application/json");
   StaticJsonDocument<300> jsonDoc;
   Serial.println("get motor bit"); 
   
   String motorvalue = readFile (SPIFFS, motorPath);

   jsonDoc["motorstatus"] = motorvalue;
   
   serializeJson(jsonDoc, *response);
   
   request->send(response);
}
void getFullState(AsyncWebServerRequest *request)
{
   if(!checkHeader(request))
   {
     request->send(401);
     return;
   }
  
   AsyncResponseStream *response = request->beginResponseStream("application/json");
   StaticJsonDocument<300> jsonDoc;
   Serial.println("get thresholds bit"); 

   String motorvalue = readFile (SPIFFS, motorPath);
   jsonDoc["motorstatus"] = motorvalue;
   
   String lightvalue = readFile (SPIFFS, lightPath);
   jsonDoc["lightstatus"] = lightvalue;

   digitalWrite(wlpower, HIGH);  // turn the sensor ON
   delay(10);   
   int wlvalue = analogRead(wlsignal);
   digitalWrite(wlpower, LOW);
   jsonDoc["waterlevel"] = wlvalue;
   jsonDoc["waterlevel2"] = getVL53L0XDistance();

   int valuel = analogRead(smpin);
   valuel = 100-((valuel*100L)/4095);
   jsonDoc["soilmoisture"] = valuel;
   


   
   tempsensors.requestTemperatures(); 
   float temperatureC = tempsensors.getTempCByIndex(0);
   float temperatureF = tempsensors.getTempFByIndex(0);  
   jsonDoc["temperatureC"] = temperatureC;
   jsonDoc["temperatureF"] = temperatureF;


   LDR_Val = analogRead(ldrsensor);   /*Analog read LDR value*/   
   jsonDoc["lightint"] = LDR_Val;

   String autowateroption = readFile (SPIFFS, autowaterPath);
   jsonDoc["autowater"] = autowateroption;
   /*
   String highvalue = readFile (SPIFFS, HthresholdPath);
   String lowvalue = readFile (SPIFFS, LthresholdPath);
   String autowateroption = readFile (SPIFFS, autowaterPath);

   jsonDoc["highvalue"] = highvalue;
   jsonDoc["lowvalue"] = lowvalue;
   jsonDoc["autowater"] = autowateroption;
   */
   serializeJson(jsonDoc, *response);
   
   request->send(response);
}

void getThresholds(AsyncWebServerRequest *request)
{
   if(!checkHeader(request))
   {
     request->send(401);
     return;
   }
  
   AsyncResponseStream *response = request->beginResponseStream("application/json");
   StaticJsonDocument<300> jsonDoc;
   Serial.println("get thresholds bit"); 
   
   String highvalue = readFile (SPIFFS, HthresholdPath);
   String lowvalue = readFile (SPIFFS, LthresholdPath);
   String autowateroption = readFile (SPIFFS, autowaterPath);

   jsonDoc["highvalue"] = highvalue;
   jsonDoc["lowvalue"] = lowvalue;
   jsonDoc["autowater"] = autowateroption;
   
   serializeJson(jsonDoc, *response);
   
   request->send(response);
}

void setMotor(AsyncWebServerRequest * request, uint8_t *data, size_t len, size_t index, size_t total)
{
   if(!checkHeader(request))
   {
     request->send(401);
     return;
   }
  
  String bodyContent = GetBodyContent(data, len);

  StaticJsonDocument<200> doc;
  DeserializationError error = deserializeJson(doc, bodyContent);
  if (error) { request->send(400); return;}
  motorStatus = doc["motorstatus"];
  Serial.println(motorStatus);
  
  if (motorStatus == true){
    writeFile(SPIFFS, motorPath, "1");
  }
  else{
    writeFile(SPIFFS, motorPath, "0");
  }

  request->send(200);
}


void setLight(AsyncWebServerRequest * request, uint8_t *data, size_t len, size_t index, size_t total)
{
   if(!checkHeader(request))
   {
     request->send(401);
     return;
   }
  
  String bodyContent = GetBodyContent(data, len);

  StaticJsonDocument<200> doc;
  DeserializationError error = deserializeJson(doc, bodyContent);
  if (error) { request->send(400); return;}
  lightStatus = doc["lightstatus"];
  Serial.println("Set light status");
  Serial.println(lightStatus);
  String redvaluee = doc["red"];
  String bluevaluee = doc["blue"];
  String greenvaluee = doc["green"];
  
  if (lightStatus == true){
    writeFile(SPIFFS, lightPath, "1");
    if(redvaluee != "null" && !redvaluee.isEmpty()){
      writeFile(SPIFFS, rpath, redvaluee.c_str());
    }
    if(greenvaluee != "null" && !greenvaluee.isEmpty()){
       writeFile(SPIFFS, gpath, greenvaluee.c_str());
    }
    if(bluevaluee != "null" && !bluevaluee.isEmpty()){
      writeFile(SPIFFS, bpath, bluevaluee.c_str());
    }
  }
  else{
    writeFile(SPIFFS, lightPath, "0");
    /*
    writeFile(SPIFFS, rpath, "0");
    writeFile(SPIFFS, gpath, "0");
    writeFile(SPIFFS, bpath, "0");
    */
  }

  request->send(200);
}

void setThresholds(AsyncWebServerRequest * request, uint8_t *data, size_t len, size_t index, size_t total)
{
   if(!checkHeader(request))
   {
     request->send(401);
     return;
   }
  
  String bodyContent = GetBodyContent(data, len);

  StaticJsonDocument<200> doc;
  DeserializationError error = deserializeJson(doc, bodyContent);
  if (error) { request->send(400); return;}
  String highval = doc["highval"];
  String lowval = doc["lowval"];
  String waterauto = doc["autowater"];
  
  Serial.println(highval);
  Serial.println(lowval);

  writeFile(SPIFFS, autowaterPath, waterauto.c_str());

  
  writeFile(SPIFFS, LthresholdPath, lowval.c_str());
  writeFile(SPIFFS, HthresholdPath, highval.c_str());
  
  request->send(200);
  
  delay(100); 
  //if(waterauto.c_str() != "1")//Switching off motor if it is running
  //{
    writeFile(SPIFFS, motorPath, "0");
  //} 
}


void setup() {
  // Serial port for debugging purposes
  Serial.begin(115200);
  FastLED.addLeds<WS2812, LED_PINDATA, GRB>(leds, NUM_LEDS);
  tempsensors.begin();

  initSPIFFS();

  //Need to check whether SPIFFs exisits
   String initAutoWater = readFile (SPIFFS, autowaterPath);
   if(initAutoWater != "0" && initAutoWater != "1"){
    writeFile(SPIFFS, autowaterPath, "0");
    writeFile(SPIFFS, LthresholdPath, "20");  
    writeFile(SPIFFS, HthresholdPath, "80");
   }

  pinMode(lightPin, OUTPUT);
  digitalWrite(lightPin, LOW);

  pinMode(motorPin, OUTPUT);
  digitalWrite(motorPin, LOW);

  pinMode(wlpower, OUTPUT);   // configure pin as an OUTPUT
  digitalWrite(wlpower, LOW); // turn the sensor OFF

  
  
  // Load values saved in SPIFFS
  ssid = readFile(SPIFFS, ssidPath);
  pass = readFile(SPIFFS, passPath);
  ip = readFile(SPIFFS, ipPath);
  gateway = readFile (SPIFFS, gatewayPath);
  
  
  Serial.println(ssid);
  Serial.println(pass);
  Serial.println(ip);
  Serial.println(gateway);
  Serial.println(motor);
  Serial.println(light);

  if(initWiFi()) {
    Serial.println(WiFi.localIP());
    
    server.on("/api/getLightInt", HTTP_GET, getLightInt);
    server.on("/api/getTemperature", HTTP_GET, getTemperature);
    server.on("/api/getSoilMoisture", HTTP_GET, getSoilMoisture);
    server.on("/api/getWaterLevel", HTTP_GET, getWaterLevel);
    
    server.on("/api/setLight", HTTP_POST, [](AsyncWebServerRequest * request){}, NULL, setLight);
    server.on("/api/getLight", HTTP_GET, getLight);
    
    server.on("/api/setMotor", HTTP_POST, [](AsyncWebServerRequest * request){}, NULL, setMotor);
    server.on("/api/getMotor", HTTP_GET, getMotor);
    server.on("/api/getFullState", HTTP_GET, getFullState);

    

    server.on("/api/setThresholds", HTTP_POST, [](AsyncWebServerRequest * request){}, NULL, setThresholds);
    server.on("/api/getThresholds", HTTP_GET, getThresholds);

    DefaultHeaders::Instance().addHeader("Access-Control-Allow-Origin", "*");
    DefaultHeaders::Instance().addHeader("Access-Control-Allow-Methods","GET,POST,PUT,OPTIONS");
    DefaultHeaders::Instance().addHeader("Access-Control-Allow-Headers","Content-Type, x-requested-with, API_Key");
    server.onNotFound([](AsyncWebServerRequest *request) {
      if (request->method() == HTTP_OPTIONS) {
        request->send(200);
      } else {
        request->send(404);
      }
    });

    AsyncElegantOTA.begin(&server);    // Start ElegantOTA
    server.begin();

    Serial.println("API server started");
  
   }
   // else
  if(true)////Temporarity running both wifi manager APIs as well 
  {
    // Connect to Wi-Fi network with SSID and password
    Serial.println("Setting AP (Access Point)");
    // NULL sets an open Access Point
    WiFi.softAP("ESP-WIFI-MANAGER", NULL);

    IPAddress IP = WiFi.softAPIP();
    Serial.print("AP IP address: ");
    Serial.println(IP); 

    // Web Server Root URL
    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
      request->send(SPIFFS, "/wifimanager.html", "text/html");
    });
    
    server.serveStatic("/", SPIFFS, "/");
    
    server.on("/", HTTP_POST, [](AsyncWebServerRequest *request) {
      int params = request->params();
      for(int i=0;i<params;i++){
        AsyncWebParameter* p = request->getParam(i);
        if(p->isPost()){
          // HTTP POST ssid value
          if (p->name() == PARAM_INPUT_1) {
            ssid = p->value().c_str();
            Serial.print("SSID set to: ");
            Serial.println(ssid);
            // Write file to save value
            writeFile(SPIFFS, ssidPath, ssid.c_str());
          }
          // HTTP POST pass value
          if (p->name() == PARAM_INPUT_2) {
            pass = p->value().c_str();
            Serial.print("Password set to: ");
            Serial.println(pass);
            // Write file to save value
            writeFile(SPIFFS, passPath, pass.c_str());
          }
          // HTTP POST ip value
          if (p->name() == PARAM_INPUT_3) {
            ip = p->value().c_str();
            Serial.print("IP Address set to: ");
            Serial.println(ip);
            // Write file to save value
            writeFile(SPIFFS, ipPath, ip.c_str());
          }
          // HTTP POST gateway value
          if (p->name() == PARAM_INPUT_4) {
            gateway = p->value().c_str();
            Serial.print("Gateway set to: ");
            Serial.println(gateway);
            // Write file to save value
            writeFile(SPIFFS, gatewayPath, gateway.c_str());
          }
           // HTTP POST gateway value
          if (p->name() == PARAM_INPUT_5) {
            apisecret = p->value().c_str();
            Serial.print("Secret set to: ");
            Serial.println(apisecret);
            // Write file to save value
            writeFile(SPIFFS, apisecretPath, apisecret.c_str());
          }
          //Serial.printf("POST[%s]: %s\n", p->name().c_str(), p->value().c_str());
        }
      }
      request->send(200, "text/plain", "Done. ESP will restart, connect to your router and go to IP address: " + ip);
      delay(3000);
      ESP.restart();
    });
    server.begin();
  }

  Serial.println("Adafruit VL53L0X test");
  lox.begin();
  /*
  if (!lox.begin()) {
    Serial.println(F("Failed to boot VL53L0X"));
    while(1);
  }
  */

}

int getVL53L0XDistance(){
  VL53L0X_RangingMeasurementData_t measure;
    
  Serial.print("Reading a measurement... ");
  lox.rangingTest(&measure, false); // pass in 'true' to get debug data printout!

  int rangedist = measure.RangeMilliMeter;

  if (measure.RangeStatus != 4) {  // phase failures have incorrect data
    Serial.print("Distance (mm): "); Serial.println(measure.RangeMilliMeter);
  } else {
    Serial.println(" out of range ");
    rangedist = -1;
  }
  return  rangedist;
}

unsigned long mStartTime;
String previousmotor = "0";
int smlevel;
float smpercentage;
int highthresholdINT;
int lowthresholdINT;
int redint;
int blueint;
int greenint;

void loop() {
  
  
  motor = readFile (SPIFFS, motorPath);
  light = readFile (SPIFFS, lightPath);
  autowater2 = readFile (SPIFFS, autowaterPath);

  //Serial.println("Light value: " + light);

  lowT = readFile (SPIFFS, LthresholdPath);
  highT = readFile (SPIFFS, HthresholdPath);

  redv = readFile (SPIFFS, rpath);
  greenv = readFile (SPIFFS, gpath);
  bluev = readFile (SPIFFS, bpath);

  redint = redv.toInt();
  greenint = greenv.toInt();
  blueint = bluev.toInt();

  for (int i = 0; i <= 35; i++) {
              leds[i] = CRGB ( redint, greenint, blueint);
              FastLED.show();}

  highthresholdINT = highT.toInt();
  lowthresholdINT = lowT.toInt();

  smlevel = analogRead(smpin);
  //smpercentage = ((4095-smlevel)/4095)*100;
  smpercentage = 100-((smlevel*100L)/4095);
  //Serial.println("Moisture value");
  //Serial.println(smpercentage);
  //Serial.println("Autowater2 value");
  //Serial.println(autowater2);
  
  if (autowater2 == "1"){
    //Serial.println("Low Threshold value");
    //Serial.println(lowthresholdINT);
    if (smpercentage < lowthresholdINT){
      writeFile(SPIFFS, motorPath, "1");
    }
    if (smpercentage >= highthresholdINT){
      writeFile(SPIFFS, motorPath, "0");
    }
  }
 
  if (motor == "1"){
    digitalWrite(motorPin, HIGH);    
    if(previousmotor == "0"){
      previousmotor="1";
      mStartTime = millis();
    }
  
    //Serial.println(mStartTime);
    if(millis() - mStartTime >= 4000)
    {
      digitalWrite(motorPin, LOW);
    }
    if(millis() - mStartTime >= 18000)
    {
      digitalWrite(motorPin, HIGH);
      mStartTime = millis();
      previousmotor="0";
    }
  }
  else{
    previousmotor = "0";
    digitalWrite(motorPin, LOW);
  }

  if (light == "1"){
    digitalWrite(lightPin, HIGH);
  }
  else{
    digitalWrite(lightPin, LOW);
  }
  
}
