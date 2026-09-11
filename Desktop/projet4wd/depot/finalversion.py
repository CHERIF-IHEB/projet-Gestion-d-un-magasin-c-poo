import machine
import network
import socket
import time


# ============================================================
# CONFIGURATION
# ============================================================

VITESSE = 80
DISTANCE_SECURITE = 20

SSID = "ROBOT_4WD"
PASSWORD = "robot1234"
PORT = 5000


# ============================================================
# L298N
# ============================================================

ena = machine.PWM(machine.Pin(2))
enb = machine.PWM(machine.Pin(7))

ena.freq(1000)
enb.freq(1000)

in1 = machine.Pin(3, machine.Pin.OUT)
in2 = machine.Pin(4, machine.Pin.OUT)

in3 = machine.Pin(5, machine.Pin.OUT)
in4 = machine.Pin(6, machine.Pin.OUT)


# ============================================================
# LED + BUZZER
# ============================================================

led_verte = machine.Pin(11, machine.Pin.OUT)
led_rouge = machine.Pin(12, machine.Pin.OUT)
buzzer = machine.Pin(13, machine.Pin.OUT)


# ============================================================
# HC-SR04
# ============================================================

trig = machine.Pin(16, machine.Pin.OUT)
echo = machine.Pin(17, machine.Pin.IN)


# ============================================================
# PWM
# ============================================================

def pwm(vitesse):

    if vitesse < 0:
        vitesse = 0

    if vitesse > 100:
        vitesse = 100

    return int(vitesse * 655.35)


# ============================================================
# ULTRASON
# ============================================================

def lire_distance():

    trig.low()
    time.sleep_us(2)

    trig.high()
    time.sleep_us(10)

    trig.low()

    timeout = time.ticks_us()

    while echo.value() == 0:

        if time.ticks_diff(time.ticks_us(), timeout) > 30000:
            return -1

    debut = time.ticks_us()

    timeout = time.ticks_us()

    while echo.value() == 1:

        if time.ticks_diff(time.ticks_us(), timeout) > 30000:
            return -1

    fin = time.ticks_us()

    duree = time.ticks_diff(fin, debut)

    return (duree * 0.0343) / 2


# ============================================================
# STOP
# ============================================================

def stop():

    in1.low()
    in2.low()

    in3.low()
    in4.low()

    ena.duty_u16(0)
    enb.duty_u16(0)


# ============================================================
# TES MOUVEMENTS VALIDES
# NE PAS MODIFIER
# ============================================================

def gauche():

    in1.high()
    in2.low()

    in3.high()
    in4.low()

    ena.duty_u16(pwm(VITESSE))
    enb.duty_u16(pwm(VITESSE))

    print("gauche")


def droite():

    in1.low()
    in2.high()

    in3.low()
    in4.high()

    ena.duty_u16(pwm(VITESSE))
    enb.duty_u16(pwm(VITESSE))

    print("droite")


def reculer():

    in1.high()
    in2.low()

    in3.low()
    in4.high()

    ena.duty_u16(pwm(VITESSE))
    enb.duty_u16(pwm(VITESSE))

    print("reculer")


def avancer():

    in1.low()
    in2.high()

    in3.high()
    in4.low()

    ena.duty_u16(pwm(VITESSE))
    enb.duty_u16(pwm(VITESSE))

    print("avancer")


# ============================================================
# SIGNALISATION
# ============================================================

def voie_libre():

    led_verte.high()
    led_rouge.low()
    buzzer.low()


def obstacle():

    led_verte.low()
    led_rouge.high()
    buzzer.high()


# ============================================================
# CREATION DU WIFI DU ROBOT
# ============================================================

ap = network.WLAN(network.AP_IF)

ap.active(True)

ap.config(
    essid=SSID,
    password=PASSWORD
)

print()
print("Création du réseau Wi-Fi...")

while not ap.active():
    time.sleep(0.1)

print("Wi-Fi actif !")
print("SSID :", SSID)
print("IP Pico :", ap.ifconfig()[0])


# ============================================================
# SERVEUR TCP
# ============================================================

serveur = socket.socket(
    socket.AF_INET,
    socket.SOCK_STREAM
)

serveur.setsockopt(
    socket.SOL_SOCKET,
    socket.SO_REUSEADDR,
    1
)

serveur.bind(
    ("0.0.0.0", PORT)
)

serveur.listen(1)

print("Serveur TCP prêt")
print("Port :", PORT)
print()
print("En attente du PC...")


# ============================================================
# BOUCLE SERVEUR
# ============================================================

stop()
voie_libre()

while True:

    connexion = None

    try:

        connexion, adresse = serveur.accept()

        print()
        print("PC connecté :", adresse)

        # permet de continuer à tester l'ultrason
        # même sans nouvelle commande
        connexion.settimeout(0.1)

        commande_actuelle = "S"

        while True:

            # ================================================
            # RECEPTION
            # ================================================

            try:

                data = connexion.recv(1)

                if not data:
                    print("PC déconnecté")
                    break

                commande = data.decode()

                commande_actuelle = commande

                print("Commande reçue :", commande)

            except OSError:
                # timeout normal
                pass


            # ================================================
            # ULTRASON
            # ================================================

            distance = lire_distance()

            obstacle_proche = (
                distance > 0 and
                distance < DISTANCE_SECURITE
            )


            # ================================================
            # SECURITE EN AVANT
            # ================================================

            if commande_actuelle == "r":

                if obstacle_proche:

                    stop()
                    obstacle()

                    print(
                        "OBSTACLE :",
                        round(distance, 1),
                        "cm"
                    )

                else:

                    voie_libre()
                    avancer()


            # ================================================
            # RECULER
            # ================================================

            elif commande_actuelle == "l":

                voie_libre()
                reculer()


            # ================================================
            # GAUCHE
            # ================================================

            elif commande_actuelle == "f":

                voie_libre()
                gauche()


            # ================================================
            # DROITE
            # ================================================

            elif commande_actuelle == "b":

                voie_libre()
                droite()


            # ================================================
            # STOP
            # ================================================

            elif commande_actuelle == "S":

                stop()
                voie_libre()


            time.sleep(0.02)


    except Exception as erreur:

        print("Erreur :", erreur)


    finally:

        stop()

        if connexion:

            connexion.close()

        print("En attente d'une nouvelle connexion...")