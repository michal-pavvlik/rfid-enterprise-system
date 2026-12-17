import serial
import requests

with serial.Serial('/dev/ttyUSB0', 9600, timeout=20) as ser:
    line = ser.readline()
    line = line.decode('utf-8').rstrip()

    gate_id = line.split()[0]
    key_rfid = line.split()[1]

    request_str = f"http://localhost:8000/can_accesskey_enter_accessgate/?key_rfid={key_rfid}&gate_id={gate_id}"
    r = requests.get(request_str)
    ser.write(r.text.encode('utf-8'))

#TODO add requests library, test if request is successfull, make it so it doesn't read RFID reader ready at start