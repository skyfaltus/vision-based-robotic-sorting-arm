import serial
import json
import time

# use same port and baud as arduino
PORT = "COM4"       
BAUD = 9600

def main():
    # make sure json is in same folder path as this script
    with open("commands.json") as file:
        # store json as list of dictionaries
        steps = json.load(file)

    ser = serial.Serial(PORT, BAUD, timeout=1)
    time.sleep(2)

    # wait for the Arduino's initial "ready" (homing complete) before sending anything
    print("Waiting for Arduino to finish homing...")
    while True:
        # try to read data from arduino decoding back to string
        response = ser.readline().decode("utf-8").strip()
        if response:
            print(f"Arduino: {response}")
        if response == "ready":
            break

    # for each json line:
    for step in steps:
        # convert dictionary into string
        line = json.dumps(step)
        print(f"Sending: {line}")
        # encode to bytes and send over serial
        ser.write((line + "\n").encode("utf-8"))

        # similar to earlier wait for ready before sending the next command
        while True:
            response = ser.readline().decode("utf-8").strip()
            if response:
                print(f"Arduino: {response}")
            if response == "ready":
                break

    # free the serial connection
    ser.close() 

if __name__ == "__main__":
    main()