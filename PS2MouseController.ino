#include <ps2zhuji.h>

#define DATA_PIN  5
#define CLOCK_PIN 6

// 定义四个方向对应的IO口
#define PIN_UP    8
#define PIN_DOWN  9
#define PIN_LEFT  10
#define PIN_RIGHT 11

PS2 mouse(CLOCK_PIN, DATA_PIN);

// 连续移动时，允许短时间内无位移包，避免输出信号瞬时跳变
const unsigned long SIGNAL_HOLD_MS = 25;

unsigned long upUntilMs = 0;
unsigned long downUntilMs = 0;
unsigned long leftUntilMs = 0;
unsigned long rightUntilMs = 0;

bool lastUp = false;
bool lastDown = false;
bool lastLeft = false;
bool lastRight = false;

const unsigned long HEARTBEAT_INTERVAL_MS = 500;
unsigned long lastHeartbeatMs = 0;
bool heartbeatState = false;

void setup() {
  Serial.begin(9600);
  Serial.println("setup!");

  // 设置引脚为输出模式
  pinMode(PIN_UP, OUTPUT);
  pinMode(PIN_DOWN, OUTPUT);
  pinMode(PIN_LEFT, OUTPUT);
  pinMode(PIN_RIGHT, OUTPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  
  // 初始化为无效电平（高电平，有效电平为0）
  digitalWrite(PIN_UP, HIGH);
  digitalWrite(PIN_DOWN, HIGH);
  digitalWrite(PIN_LEFT, HIGH);
  digitalWrite(PIN_RIGHT, HIGH);

  // 初始化PS/2鼠标
  // 进入Reset模式
  mouse.write(0xff);
  mouse.read(); // 读取自检结果 (0xaa 成功)
  mouse.read(); // 读取设备ID (0x00 鼠标)
  
  // 进入Remote(轮询)模式，这样我们可以主动请求数据
  mouse.write(0xf0);
  
  Serial.println("PS/2 Mouse Initialized!");
}

void loop() {
  unsigned long nowMs = millis();

  // 请求数据
  mouse.write(0xeb);
  
  // 获取返回的三个字节数据
  uint8_t m = mouse.read(); // 包含按钮状态、X/Y正负符号位
  uint8_t x = mouse.read(); // X轴位移
  uint8_t y = mouse.read(); // Y轴位移

  bool isUp = false, isDown = false, isLeft = false, isRight = false;

  // 检查X轴移动 (Bit 4为X的符号位：1表示负(向左)，0表示正(向右))
  if (x != 0) {
    if (m & (1 << 4)) {
      leftUntilMs = nowMs + SIGNAL_HOLD_MS;
    } else {
      rightUntilMs = nowMs + SIGNAL_HOLD_MS;
    }
  }

  // 检查Y轴移动 (Bit 5为Y的符号位：1表示负(向下)，0表示正(向上))
  if (y != 0) {
    if (m & (1 << 5)) {
      downUntilMs = nowMs + SIGNAL_HOLD_MS;
    } else {
      upUntilMs = nowMs + SIGNAL_HOLD_MS;
    }
  }

  isUp = nowMs < upUntilMs;
  isDown = nowMs < downUntilMs;
  isLeft = nowMs < leftUntilMs;
  isRight = nowMs < rightUntilMs;

  // 对应方向有效时输出低电平（0），否则输出高电平（1）
  // 仅在状态改变时写引脚，进一步减少毛刺
  if (isUp != lastUp) {
    digitalWrite(PIN_UP, isUp ? LOW : HIGH);
    lastUp = isUp;
  }
  if (isDown != lastDown) {
  digitalWrite(PIN_DOWN, isDown ? LOW : HIGH);
  lastDown = isDown;
  }
  if (isLeft != lastLeft) {
    digitalWrite(PIN_LEFT, isLeft ? LOW : HIGH);
    lastLeft = isLeft;
  }
  if (isRight != lastRight) {
    digitalWrite(PIN_RIGHT, isRight ? LOW : HIGH);
    lastRight = isRight;
  }

  // 运行指示灯闪烁（心跳）
  if (nowMs - lastHeartbeatMs >= HEARTBEAT_INTERVAL_MS) {
    lastHeartbeatMs = nowMs;
    heartbeatState = !heartbeatState;
    digitalWrite(LED_BUILTIN, heartbeatState ? HIGH : LOW);
  }

  // 稍微延迟以防更新过快
  delay(10);
}
