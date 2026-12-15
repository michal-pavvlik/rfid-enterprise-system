import serial
import requests

with serial.Serial('/dev/ttyUSB0', 9600, timeout=10) as ser:
    line = ser.readline()
    print(line)
    key_rfid = line.split()[0]
    gate_id = line.split()[1]

    request_str = f"http://localhost:8000/can_accesskey_enter_accessgate/?key_rfid={key_rfid}&gate_id={gate_id}"
    r = requests.get(request_str)
    print(r)
#TODO add requests library, test if request is successfull