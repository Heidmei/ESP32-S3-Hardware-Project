const int LED_PIN = 4;      // LED 接 GPIO 4
const int BUTTON_PIN = 5;   // 按键接 GPIO 5

bool ledState = false;
int buttonCount = 0;

// 按键非阻塞消抖变量
int lastButtonState = HIGH;
int buttonState = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 30; // 30ms消抖

// 串口超长字符处理变量
bool isDiscardingLongLine = false;

void setup() {
  Serial.begin(115200);
  
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW); // 启动时 LED 关闭
  
  pinMode(BUTTON_PIN, INPUT_PULLUP); // 内部上拉
  Serial.println("READY");
}

void loop() {
  // ================= 1. 按键处理 (非阻塞) =================
  int reading = digitalRead(BUTTON_PIN);
  
  // 如果电平发生变化，重置时间
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  // 稳定时间超过消抖时间
  if ((millis() - lastDebounceTime) > debounceDelay) {
    // 确认是从高变低（按下动作）
    if (reading == LOW && buttonState == HIGH) {
      buttonCount++;
      ledState = !ledState;
      digitalWrite(LED_PIN, ledState);
      
      // 打印按键反馈
      Serial.print("BUTTON COUNT=");
      Serial.print(buttonCount);
      Serial.print(" LED=");
      Serial.println(ledState ? 1 : 0);
    }
    buttonState = reading; // 更新稳定状态
  }
  lastButtonState = reading;

  // ================= 2. 串口处理 (非阻塞) =================
  if (Serial.available() > 0) {
    String command = Serial.readStringUntil('\n'); // 读到换行符
    command.trim(); // 去除 \r 和多余空格
    
    // 处理空行
    if (command.length() == 0) {
      return; 
    }

    // 处理超长指令
    if (command.length() > 32) {
      if (!isDiscardingLongLine) {
        Serial.println("ERR");
        isDiscardingLongLine = true; // 防止重复输出ERR
      }
      return;
    } else {
      isDiscardingLongLine = false; // 重置超长标志
    }

    // 严格区分大小写处理指令
    if (command == "ON") {
      ledState = true;
      digitalWrite(LED_PIN, HIGH);
      Serial.println("OK LED=1");
    } 
    else if (command == "OFF") {
      ledState = false;
      digitalWrite(LED_PIN, LOW);
      Serial.println("OK LED=0");
    } 
    else if (command == "STATUS") {
      Serial.print("LED=");
      Serial.print(ledState ? 1 : 0);
      Serial.print(" COUNT=");
      Serial.println(buttonCount);
    } 
    else if (command == "RESET") {
      buttonCount = 0;
      Serial.println("OK COUNT=0");
    } 
    else {
      // 其他所有非法的、拼错的指令
      Serial.println("ERR");
    }
  }
}
