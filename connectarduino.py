import serial 
import time 
arduino = serial.Serial(port='COM3', baudrate=9800, timeout=.1) 
def write_read(x): 
	   arduino.write(bytes(x, 'utf-8')) 
	   time.sleep(0.05) 
	   data = arduino.readline() 
	   return data 
num = "read"; # Taking input from user
time.sleep(3)
value = write_read(num) 
print(value) # printing the value 
