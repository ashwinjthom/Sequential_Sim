import serial
import pyautogui
from pynput.keyboard import Controller
import time
import sys

COM_PORT = "COM4"
BAUD_RATE = 115200

keyboard = Controller()

def main():
    try:
        print(f"Connecting to {COM_PORT}...")
        ser = serial.Serial(COM_PORT, BAUD_RATE, timeout=1)
        time.sleep(2)  # Wait for serial connection to stabilize
        print("Connected! Listening for button presses...")
        print("Press Ctrl+C to exit\n")
        
        while True:
            data = ser.read(1)
            if data:
                char = data.decode('utf-8')
                if char == 'k' or char == 'l':
                    keyboard.type(char)
    
    except serial.SerialException as e:
        print(f"Error: Could not connect to {COM_PORT}")
        print(f"Details: {e}")
        print("Make sure the COM port is correct and ESP32 is connected")
        sys.exit(1)
    except KeyboardInterrupt:
        print("\n\nExiting...")
        ser.close()
        sys.exit(0)

if __name__ == "__main__":
    main()