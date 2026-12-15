/**
 * @file FastInOut_Benchmark.ino
 * @brief Banc d'essai comparatif (benchmark) entre `FastInOut` (v2.1) et les fonctions standard
 * d'Arduino (`digitalWrite`, `digitalRead`, `pinMode`).
 *
 * @author Cordier Yves (http://altituduino.com)
 * @date 2020-2026
 */

#include <FastInOut.h>

constexpr uint8_t TEST_PIN = LED_BUILTIN;
constexpr uint32_t ITERATIONS = 100000UL;

FastInOut fastPin(TEST_PIN, OUTPUT);
volatile uint32_t sink = 0;

void printResult(const char* label, uint32_t stdMicros, uint32_t fastMicros)
{
  Serial.print(label);
  Serial.print(F(" -> Standard: "));
  Serial.print(stdMicros);
  Serial.print(F(" us | FastInOut: "));
  Serial.print(fastMicros);
  Serial.print(F(" us | Gain: "));
  if (fastMicros > 0)
  {
    Serial.print((float)stdMicros / (float)fastMicros, 2);
    Serial.println(F("x"));
  }
  else
  {
    Serial.println(F("N/A"));
  }
}

void runBenchmark()
{
  uint32_t t0, t1;
  uint32_t stdWriteTime, fastWriteTime;
  uint32_t stdReadTime, fastReadTime;
  uint32_t stdModeTime, fastModeTime;

  Serial.println(F("=================================================="));
  Serial.println(F("Benchmark FastInOut v2.1 (100 000 iterations)"));
  Serial.println(F("=================================================="));

  fastPin.changeMode(OUTPUT);
  t0 = micros();
  for (uint32_t i = 0; i < ITERATIONS; i++)
  {
    digitalWrite(TEST_PIN, HIGH);
    digitalWrite(TEST_PIN, LOW);
  }
  t1 = micros();
  stdWriteTime = t1 - t0;

  t0 = micros();
  for (uint32_t i = 0; i < ITERATIONS; i++)
  {
    fastPin.set();
    fastPin.reset();
  }
  t1 = micros();
  fastWriteTime = t1 - t0;
  printResult("Ecriture (HIGH+LOW)", stdWriteTime, fastWriteTime);

  fastPin.changeMode(INPUT_PULLUP);
  t0 = micros();
  for (uint32_t i = 0; i < ITERATIONS; i++)
  {
    sink += digitalRead(TEST_PIN);
  }
  t1 = micros();
  stdReadTime = t1 - t0;

  t0 = micros();
  for (uint32_t i = 0; i < ITERATIONS; i++)
  {
    sink += fastPin.read();
  }
  t1 = micros();
  fastReadTime = t1 - t0;
  printResult("Lecture  (INPUT_PULLUP)", stdReadTime, fastReadTime);

  t0 = micros();
  for (uint32_t i = 0; i < ITERATIONS; i++)
  {
    pinMode(TEST_PIN, OUTPUT);
    pinMode(TEST_PIN, INPUT_PULLUP);
  }
  t1 = micros();
  stdModeTime = t1 - t0;

  t0 = micros();
  for (uint32_t i = 0; i < ITERATIONS; i++)
  {
    fastPin.changeMode(OUTPUT);
    fastPin.changeMode(INPUT_PULLUP);
  }
  t1 = micros();
  fastModeTime = t1 - t0;
  printResult("Mode     (OUT+IN_PULLUP)", stdModeTime, fastModeTime);

  fastPin.changeMode(OUTPUT);
  fastPin.reset();
  Serial.println();
}

void setup()
{
  Serial.begin(115200);
  while (!Serial && millis() < 3000)
  {
    ;
  }
  delay(500);
  runBenchmark();
}

void loop()
{
  delay(10000);
  runBenchmark();
}
