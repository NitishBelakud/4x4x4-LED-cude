// 4x4x4 LED CUBE – Arduino UNO
// Uses multiplexing: 16 column pins (anodes), 4 layer pins (cathodes)

const byte numLayers = 4;
const byte numCols   = 16;

// ---- PIN MAPPING ----
// Change these if your wiring is different.
const byte colPins[numCols] = {
  0, 1, 2, 3,   // C0–C3
  4, 5, 6, 7,   // C4–C7
  8, 9, 10, 11, // C8–C11
  12, 13, A0, A1 // C12–C15
};

const byte layerPins[numLayers] = {
  A2, A3, A4, A5 // LAYER0..3 (bottom to top)
};

// cube[z][y][x]  -> 1 = ON, 0 = OFF
bool cube[4][4][4];

// ------------- BASIC HELPERS -------------

void clearCube() {
  for (byte z = 0; z < 4; z++)
    for (byte y = 0; y < 4; y++)
      for (byte x = 0; x < 4; x++)
        cube[z][y][x] = 0;
}

void setVoxel(byte x, byte y, byte z, bool state) {
  if (x > 3 || y > 3 || z > 3) return;
  cube[z][y][x] = state;
}

// Turn ALL layers off
void allLayersOff() {
  for (byte z = 0; z < numLayers; z++) {
    // cathodes inactive -> HIGH
    digitalWrite(layerPins[z], HIGH);
  }
}

// Refresh display once (one full scan of all 4 layers)
void refreshCubeOnce() {
  for (byte z = 0; z < numLayers; z++) {

    // 1) prepare columns for this layer
    for (byte c = 0; c < numCols; c++) {
      byte x = c % 4;
      byte y = c / 4;
      bool on = cube[z][y][x];
      digitalWrite(colPins[c], on ? HIGH : LOW);
    }

    // 2) enable this layer (LOW = active cathode)
    allLayersOff();
    digitalWrite(layerPins[z], LOW);

    // 3) small hold time for persistence of vision
    delayMicroseconds(1000);
  }

  // Turn off after scanning
  allLayersOff();
}

// Keep showing current cube state for "ms" milliseconds
void showCurrentFrame(unsigned int ms) {
  unsigned long start = millis();
  while (millis() - start < ms) {
    refreshCubeOnce();
  }
}

// ------------- PATTERNS -------------

// Simple pattern: layer by layer fill
void pattern_layersUpDown() {
  clearCube();

  // go up
  for (int z = 0; z < 4; z++) {
    clearCube();
    for (byte y = 0; y < 4; y++)
      for (byte x = 0; x < 4; x++)
        setVoxel(x, y, z, 1);
    showCurrentFrame(500);
  }

  // and down
  for (int z = 3; z >= 0; z--) {
    clearCube();
    for (byte y = 0; y < 4; y++)
      for (byte x = 0; x < 4; x++)
        setVoxel(x, y, z, 1);
    showCurrentFrame(500);
  }
}

// Random sparkle pattern
void pattern_randomSparkles() {
  clearCube();
  for (int step = 0; step < 80; step++) {
    // turn a random voxel on & another off
    byte x = random(0,4);
    byte y = random(0,4);
    byte z = random(0,4);
    setVoxel(x,y,z,1);

    x = random(0,4);
    y = random(0,4);
    z = random(0,4);
    setVoxel(x,y,z,0);

    showCurrentFrame(80);
  }
}

// ------------- ARDUINO STANDARD SETUP/LOOP -------------

void setup() {
  // Set all pins to OUTPUT
  for (byte i = 0; i < numCols; i++) {
    pinMode(colPins[i], OUTPUT);
    digitalWrite(colPins[i], LOW);
  }
  for (byte i = 0; i < numLayers; i++) {
    pinMode(layerPins[i], OUTPUT);
    digitalWrite(layerPins[i], HIGH); // layers off
  }

  clearCube();
}

void loop() {
  pattern_layersUpDown();
  pattern_randomSparkles();
}
