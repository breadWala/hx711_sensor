import serial
import pandas as pd

PORT = "/dev/ttyUSB0"      # change if needed
BAUD = 9600
NUM_SAMPLES = 100

ser = serial.Serial(PORT, BAUD, timeout=2)

values = []

print("Collecting data...")

while len(values) < NUM_SAMPLES:
    try:
        line = ser.readline().decode().strip()

        if line:
            print(line)

            try:
                value = float(line)
                values.append(value)
            except ValueError:
                pass

    except KeyboardInterrupt:
        break

ser.close()

df = pd.DataFrame(values, columns=["hx711_reading"])
df.to_csv("hx711_data_724.csv", index=False)

print(f"\nSaved {len(values)} readings to hx711_data_724.csv")