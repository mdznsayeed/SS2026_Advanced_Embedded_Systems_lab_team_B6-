from flask import Flask, render_template, jsonify
import paho.mqtt.client as mqtt
import json
import time
from threading import Thread

app = Flask(__name__)

latest_data = {
    "machine1": {
        "machine": "machine1",
        "temperature": "-",
        "humidity": "-",
        "vibration": "-",
        "sound": "-",
        "gas": "-",
        "status": "NO DATA",
        "last_update": "-"
    },
    "machine2": {
        "machine": "machine2",
        "temperature": "-",
        "humidity": "-",
        "vibration": "-",
        "sound": "-",
        "gas": "-",
        "status": "NO DATA",
        "last_update": "-"
    }
}

MQTT_BROKER = "localhost"
MQTT_PORT = 1883
MQTT_TOPIC = "factory/+/data"


def on_connect(client, userdata, flags, rc):
    if rc == 0:
        print("Connected to MQTT broker")
        client.subscribe(MQTT_TOPIC)
        print("Subscribed to:", MQTT_TOPIC)
    else:
        print("MQTT connection failed with code:", rc)


def on_message(client, userdata, msg):
    try:
        payload = msg.payload.decode()
        data = json.loads(payload)
        machine = data.get("machine", "unknown")

        if machine in latest_data:
            latest_data[machine] = {
                "machine": machine,
                "temperature": data.get("temperature", "-"),
                "humidity": data.get("humidity", "-"),
                "vibration": data.get("vibration", "-"),
                "sound": data.get("sound", "-"),
                "gas": data.get("gas", "-"),
                "status": data.get("status", "UNKNOWN"),
                "last_update": time.strftime("%H:%M:%S")
            }

        print("Received MQTT data:", data)

    except Exception as e:
        print("Error processing MQTT message:", e)


def mqtt_thread():
    client = mqtt.Client()
    client.on_connect = on_connect
    client.on_message = on_message
    client.connect(MQTT_BROKER, MQTT_PORT, 60)
    client.loop_forever()


@app.route("/")
def index():
    return render_template("index.html")


@app.route("/data")
def data():
    return jsonify(latest_data)


if __name__ == "__main__":
    thread = Thread(target=mqtt_thread)
    thread.daemon = True
    thread.start()
    app.run(host="0.0.0.0", port=5000, debug=False)
