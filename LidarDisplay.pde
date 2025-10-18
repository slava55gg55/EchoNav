import processing.serial.*;
import java.util.HashMap;

Serial myPort;

PVector center;
float scaleFactor;
float angleOffset = 0;

HashMap<Integer, Float> lidarPoints = new HashMap<Integer, Float>();

void setup() {
  size(1000, 1000);
  center = new PVector(500, 500);
  scaleFactor = 1;
  frameRate(10);
  textAlign(CENTER, CENTER);
  textSize(12);

  println(Serial.list()); // покажет доступные порты
  myPort = new Serial(this, Serial.list()[3], 115200);
  myPort.bufferUntil('\n'); // буферизуем до конца строки
}

void draw() {
  background(0);
  drawGrid();

  for (int ang : lidarPoints.keySet()) {
    float dist = lidarPoints.get(ang);
    float x = center.x + cos(radians(ang + angleOffset)) * dist * scaleFactor;
    float y = center.y - sin(radians(ang + angleOffset)) * dist * scaleFactor;
    fill(0, 255, 0);
    noStroke();
    rectMode(CENTER);
    rect(x, y, 6, 6);
  }

  fill(255, 0, 0);
  noStroke();
  rect(center.x, center.y, 8, 8);
}

// вызывается каждый раз, когда приходит полный пакет данных
void serialEvent(Serial p) {
  String inData = p.readStringUntil('\n');
  if (inData != null) {
    inData = trim(inData); // убираем пробелы/новые строки
    String[] parts = split(inData, ',');
    if (parts.length == 2) {
      try {
        int angle = int(parts[0]);
        float distance = float(parts[1]);
        lidarPoints.put(angle, distance); // обновляем или добавляем
      } catch(Exception e) {
        println("Ошибка разбора данных: " + inData);
      }
    }
  }
}

void drawGrid() {
  stroke(50);
  noFill();
  for (int r = 50; r <= 400; r += 50) {
    ellipse(center.x, center.y, r*2, r*2);
    fill(200);
    text(r/scaleFactor + " см", center.x + 5, center.y - r);
    noFill();
  }

  for (int a = 0; a < 360; a += 10) {
    float x = center.x + cos(radians(a + angleOffset)) * 420;
    float y = center.y - sin(radians(a + angleOffset)) * 420;
    fill(200);
    text(a, x, y);
    noFill();
  }
}
