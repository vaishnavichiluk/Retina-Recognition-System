from flask import Flask, render_template, request
import mysql.connector

app = Flask(__name__)

# Connect to the MySQL database
def get_db_connection():
    conn = mysql.connector.connect(
        host="localhost",
        user="*****",
        password="*********",
        database="retina_recognition"
    )
    return conn

# Homepage route to upload retina image
@app.route('/')
def index():
    return render_template('index.html')

# Route to compare retina images
@app.route('/upload', methods=['POST'])
def upload_image():
    uploaded_image = request.files['image']
    image_data = uploaded_image.read()

    conn = get_db_connection()
    cursor = conn.cursor(dictionary=True)
    cursor.execute("SELECT * FROM retina_data")
    records = cursor.fetchall()

    for record in records:
        if record['retina_image'] == image_data:
            # Send user details to Arduino if match is found
            user_data = f"{record['name']},{record['age']},{record['address']},{record['occupation']},{record['mobile_number']}\n"

            try:
                # Open serial port
                arduino = serial.Serial(port='COM4', baudrate=9600, timeout=1)
                # Write data to Arduino
                def write_read(x):
                    arduino.write(bytes(x, 'utf-8'))
                    time.sleep(0.05)
                time.sleep(3)
                value = write_read(user_data) 
                time.sleep(0.05) 
                arduino.close()  # Close the serial port after sending the data

    return f"Match Found: Name: {record['name']}, Age: {record['age']}, Address: {record['address']}, Occupation: {record['occupation']}, Mobile: {record['mobile_number']}"
    
    return "Match Not Found"

if __name__ == '__main__':
    app.run(debug=True)

