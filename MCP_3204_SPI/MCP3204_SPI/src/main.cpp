
#include <SPI.h>
#include <Mcp320x.h>

#define SPI_CS    	2 		   
#define ADC_VREF    3300     
#define ADC_CLK     1600000  

MCP3204 adc(ADC_VREF, SPI_CS);
void setup() {
  pinMode(SPI_CS, OUTPUT);

  digitalWrite(SPI_CS, HIGH);

  Serial.begin(9600);

  SPISettings settings(ADC_CLK, MSBFIRST, SPI_MODE0);
  SPI.begin();
  SPI.beginTransaction(settings);
}

void loop() {

  uint32_t t1;
  uint32_t t2;

  Serial.println("Reading...");

  t1 = micros();
  uint16_t raw = adc.read(MCP3204::Channel::SINGLE_0);
  t2 = micros();

  uint16_t val = adc.toAnalog(raw);

  Serial.print("value: ");
  Serial.print(raw);
  Serial.print(" (");
  Serial.print(val);
  Serial.println(" mV)");

  // sampling time
  Serial.print("Sampling time: ");
  Serial.print(static_cast<double>(t2 - t1) / 1000, 4);
  Serial.println("ms");

  delay(2000);
}