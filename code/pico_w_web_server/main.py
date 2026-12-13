# Pico W Web Server: room light switch
# Restored version (2026): rewritten from the project description because the
# original code was lost. Not tested on hardware yet.
#
# Hardware: Raspberry Pi Pico W running MicroPython, relay module on GP15
# switching the room light. Open the Pico's IP address in any browser on the
# same Wi-Fi network to turn the light on or off.
# Safety: mains lighting must go through a proper relay module rated for it.

import network
import socket
import time
from machine import Pin

SSID = "your-wifi-name"
PASSWORD = "your-wifi-password"

relay = Pin(15, Pin.OUT)
led = Pin("LED", Pin.OUT)   # on-board LED mirrors the light state
relay.value(0)


def connect_wifi():
    wlan = network.WLAN(network.STA_IF)
    wlan.active(True)
    wlan.connect(SSID, PASSWORD)
    for _ in range(20):
        if wlan.isconnected():
            break
        led.toggle()
        time.sleep(0.5)
    if not wlan.isconnected():
        raise RuntimeError("Wi-Fi connection failed")
    led.value(0)
    ip = wlan.ifconfig()[0]
    print("Connected, open http://%s" % ip)
    return ip


def page(is_on):
    state = "ON" if is_on else "OFF"
    colour = "#f5b301" if is_on else "#555"
    return """<!DOCTYPE html>
<html><head><meta name="viewport" content="width=device-width, initial-scale=1">
<title>Room light</title>
<style>
body{font-family:sans-serif;text-align:center;margin-top:60px;background:#111;color:#eee}
.lamp{font-size:28px;color:%s;margin-bottom:30px}
a{display:inline-block;padding:18px 40px;margin:10px;border-radius:10px;
  background:#2b5797;color:#fff;text-decoration:none;font-size:22px}
</style></head><body>
<div class="lamp">Light is %s</div>
<a href="/on">ON</a><a href="/off">OFF</a>
</body></html>""" % (colour, state)


def set_light(on):
    relay.value(1 if on else 0)
    led.value(1 if on else 0)


def serve():
    addr = socket.getaddrinfo("0.0.0.0", 80)[0][-1]
    server = socket.socket()
    server.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    server.bind(addr)
    server.listen(2)

    while True:
        client, _ = server.accept()
        try:
            request = client.recv(1024).decode()
            first_line = request.split("\r\n")[0]   # e.g. "GET /on HTTP/1.1"
            if " /on " in first_line:
                set_light(True)
            elif " /off " in first_line:
                set_light(False)
            body = page(relay.value() == 1)
            client.send("HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n")
            client.send(body)
        except OSError as e:
            print("Request error:", e)
        finally:
            client.close()


connect_wifi()
serve()
