#include <HX711_ADC.h>

float cf = 0.000555;

const int N = 20;

// Bowl 1 variables
float reading1;
float buffer1[N];
int idx1 = 0;
float sum1 = 0;
float average1 = 0;

// Bowl 2 variables
float reading2;
float buffer2[N];
int idx2 = 0;
float sum2 = 0;
float average2 = 0;

HX711_ADC LoadCell(14, 27);
HX711_ADC LoadCell2(23, 18);

void setup() {

  Serial.begin(9600);

  LoadCell.begin();
  LoadCell2.begin();

  LoadCell.start(2000);
  LoadCell2.start(2000);

  Serial.println("Started");

  LoadCell.tare();
  LoadCell2.tare();
}

void loop() {

  // Bowl 1
  if (LoadCell.update()) {

    reading1 = LoadCell.getData();

    sum1 -= buffer1[idx1];
    buffer1[idx1] = reading1;
    sum1 += buffer1[idx1];

    idx1 = (idx1 + 1) % N;

    average1 = sum1 / N;
  }

  // Bowl 2
  if (LoadCell2.update()) {

    reading2 = LoadCell2.getData();

    sum2 -= buffer2[idx2];
    buffer2[idx2] = reading2;
    sum2 += buffer2[idx2];

    idx2 = (idx2 + 1) % N;

    average2 = sum2 / N;
  }

  Serial.print("Bowl 1: ");
  Serial.print(average1 * cf);

  Serial.print(" g    ");

  Serial.print("Bowl 2: ");
  Serial.print(average2 * cf);

  Serial.println(" g");
}