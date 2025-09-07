const int button_test = 7;

const int baud_rate = 9600;

int loops_since_last_release = 0;
bool pressed_last_loop = false;

int loops_held_down_counter = 0;

bool broken_out = false;

const int led_pin = LED_BUILTIN;

const long interval = 1000/60;
unsigned long previous_millis = 0;

void setup() {
  // put your setup code here, to run once:
  pinMode(button_test, INPUT_PULLUP);
  pinMode(led_pin, OUTPUT);
  Serial.begin(baud_rate);
}

void loop() {
  if (broken_out) {
    digitalWrite(led_pin, LOW);
  } else {
    digitalWrite(led_pin, HIGH);
  }

  unsigned long current_millis = millis();
  if (previous_millis + interval < current_millis) {
    return;
  }

  previous_millis = current_millis;
  
  if (broken_out) {
    Serial.println(loops_held_down_counter);
    if (digitalRead(button_test) == 1) {
      loops_held_down_counter = 0;
    } else {
      loops_held_down_counter ++;

      if (loops_held_down_counter > 240) {
        broken_out = false;
        loops_held_down_counter = 0;
        //Serial.begin(baud_rate);
      }
    }
    return;
  }

  if (pressed_last_loop == true && digitalRead(button_test) == 1) {
    if (loops_since_last_release <= 120) {
      // Serial.end();
      broken_out = true;
    }
    loops_since_last_release = 0;
  } else {
    loops_since_last_release ++;
  }

  pressed_last_loop = digitalRead(button_test) == 0;
}
