import socket
import pygame
import time
import sys

ROBOT_IP = "192.168.4.1"
PORT = 5000

# ============================================================
# CONNEXION
# ============================================================
sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
sock.settimeout(5)  # Ajout d'un timeout pour éviter de bloquer indéfiniment

print("Connexion au robot...")

try:
    sock.connect((ROBOT_IP, PORT))
    print("Robot connecté !")
except Exception as e:
    print(f"Erreur de connexion : {e}")
    print("Vérifie que tu es bien connecté au Wi-Fi ROBOT_4WD")
    sys.exit()

# ============================================================
# MANETTE PS4
# ============================================================
pygame.init()
pygame.joystick.init()

if pygame.joystick.get_count() == 0:
    print("Aucune manette détectée.")
    sys.exit()

manette = pygame.joystick.Joystick(0)
manette.init()
print("Manette détectée :", manette.get_name())

# ============================================================
# COMMANDES
# ============================================================
ancienne_commande = ""

while True:
    pygame.event.pump()

    # Stick gauche
    x = manette.get_axis(0)
    y = manette.get_axis(1)

    commande = "S"  # Par défaut, Stop

    # --------------------------------------------------------
    # GESTION DES MOUVEMENTS (CORRECTION ICI)
    # On envoie les minuscules attendues par le robot
    # --------------------------------------------------------

    # AVANT (Le robot attend "r" pour avancer)
    if y < -0.5:
        commande = "r"

    # ARRIERE (Le robot attend "l" pour reculer)
    elif y > 0.5:
        commande = "l"

    # GAUCHE (Le robot attend "f" pour gauche)
    elif x < -0.5:
        commande = "f"

    # DROITE (Le robot attend "b" pour droite)
    elif x > 0.5:
        commande = "b"

    # --------------------------------------------------------
    # ENVOI UNIQUEMENT SI CHANGEMENT
    # --------------------------------------------------------
    if commande != ancienne_commande:
        try:
            sock.sendall(commande.encode())
            print("Commande envoyée :", commande)
            ancienne_commande = commande
        except Exception as e:
            print("Erreur d'envoi :", e)
            break

    time.sleep(0.02)
