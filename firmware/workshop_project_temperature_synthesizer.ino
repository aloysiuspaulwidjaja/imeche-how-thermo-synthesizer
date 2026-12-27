#define audio_pin 4
#define switch_pin 9
#define thermistor_pin A0
#define max_therm 540
#define min_therm 430
#define min_audio 200
#define max_audio 1500

void setup() {
  Serial.begin(9600);
  pinMode(audio_pin, OUTPUT);
  pinMode(switch_pin, INPUT_PULLUP);
}

void loop() {
  int switch_state = digitalRead(switch_pin);
  if(switch_state == LOW){
    int heat_value = analogRead(thermistor_pin);
    Serial.print("Raw Sensor Value: ");
    Serial.println(heat_value);

    int pitch_value = map(heat_value, max_therm, min_therm, min_audio, max_audio); 
    pitch_value = constrain(pitch_value, min_audio, max_audio);

    tone(audio_pin, pitch_value);
  }
  else{
    noTone(audio_pin);
  }
  delay(50);
}
