// Integrated EMG (iEMG) signal processing
// Uses a sliding window to integrate rectified EMG signal

#define WINDOW_SIZE 50        // Number of samples in the integration window
#define BASELINE_SAMPLES 100  // Samples to establish baseline at startup

int emg_buffer[WINDOW_SIZE];  // Circular buffer for samples
int buffer_index = 0;         // Current position in buffer
long integrated_emg = 0;      // Running sum (integral) of the window
int baseline = 512;           // EMG baseline (calibrated at startup)
const int threshold = 270;    // Activation threshold for integrated signal

void setup() {
  Serial.begin(9600);
  pinMode(7, OUTPUT);  // air pumps
  pinMode(10, OUTPUT); // valve

  // Initialize buffer with zeros
  for (int i = 0; i < WINDOW_SIZE; i++) {
    emg_buffer[i] = 0;
  }

  // Calibrate baseline - average reading at rest
  Serial.println("Calibrating baseline... keep muscle relaxed");
  long sum = 0;
  for (int i = 0; i < BASELINE_SAMPLES; i++) {
    sum += analogRead(A0);
    delay(5);
  }
  baseline = sum / BASELINE_SAMPLES;
  Serial.print("Baseline: ");
  Serial.println(baseline);
}

void loop() {
  // Read and rectify the EMG signal (absolute deviation from baseline)
  int emg_raw = analogRead(A0);
  int emg_rectified = abs(emg_raw - baseline);

  // Update sliding window integral:
  // Subtract the oldest sample, add the new sample
  integrated_emg -= emg_buffer[buffer_index];
  emg_buffer[buffer_index] = emg_rectified;
  integrated_emg += emg_rectified;

  // Move to next position in circular buffer
  buffer_index = (buffer_index + 1) % WINDOW_SIZE;

  // Output for debugging/plotting
  Serial.println(integrated_emg);

  // Threshold detection with hysteresis
  if (integrated_emg >= threshold) {
    digitalWrite(10, LOW);
    digitalWrite(7, HIGH);
    delay(1500);
  }
  else {
    digitalWrite(7, LOW);
    digitalWrite(10, HIGH);
  }

  // Small delay for consistent sampling rate (~200 Hz)
  delay(5);
}
