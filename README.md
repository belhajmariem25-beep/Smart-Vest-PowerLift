
# Smart Vest PowerLift V2

## Présentation du projet

Smart Vest PowerLift est un prototype de vêtement
intelligent destiné aux sportifs pratiquant
l'haltérophilie.

Le système permet de surveiller des paramètres
physiologiques et posturaux, de détecter des anomalies
et de transmettre les données à distance via MQTT.

## Contexte académique

- Établissement : ESPRIM
- Niveau : 5ème année EET
- Matière : Wearable Technologies
- Année universitaire : 2026-2027

## Technologies utilisées

- ESP32 DevKit V1
- Arduino C++
- Wokwi Simulator
- Wi-Fi
- MQTT / HiveMQ
- JSON

## Architecture matérielle

| Composant | GPIO | Fonction |
|---|---|---|
| DHT22 | 15 | Température et humidité |
| Potentiomètre 1 | 34 | Fréquence cardiaque simulée |
| Potentiomètre 2 | 35 | Déséquilibre postural simulé |
| LED verte | 19 | État normal |
| LED rouge | 21 | État d'alerte |
| Buzzer | 18 | Alerte sonore |

Deux résistances de 220 ohms protègent les LED.

## Fonctionnalités

- Acquisition des données toutes les deux secondes.
- Détection d'une fréquence cardiaque élevée.
- Détection d'une température anormale.
- Détection d'un déséquilibre postural.
- Alertes visuelles et sonores.
- Transmission des données au format JSON.
- Supervision à distance via HiveMQ.

## Seuils de détection

| Paramètre | Condition d'alerte |
|---|---|
| Fréquence cardiaque | Supérieure à 140 BPM |
| Température | Supérieure à 35°C ou inférieure à 10°C |
| Déséquilibre | Supérieur à 20 % |

## Communication MQTT

- Broker : broker.hivemq.com
- Port : 1883
- QoS : 0
- Topic : demo/smartvest/powerlift/2026/telemetry

## Résultats des tests

| Scénario | Résultat |
|---|---|
| État normal | Validé |
| Alerte cardiaque à 180 BPM | Validé |
| Alerte posturale à 100 % | Validé |
| Alerte thermique à 40°C | Validé |
| Activation des LED | Validé |
| Activation du buzzer | Validé |
| Publication MQTT | Validé |
| Réception MQTT à distance | Validé |

## Structure du dépôt

- sketch.ino : programme principal ESP32.
- diagram.json : architecture électronique Wokwi.
- libraries.txt : bibliothèques nécessaires.
- README.md : documentation du projet.

## Limites et perspectives

Les paramètres cardiaques et posturaux sont simulés.
Les seuils sont utilisés à des fins de démonstration
et ne constituent pas des seuils médicaux validés.

La version actuelle utilise une détection par seuils
et dépend de la disponibilité du réseau.

Les perspectives comprennent l'intégration de
capteurs textiles réels, le filtrage des signaux,
TinyML, l'optimisation énergétique et l'autonomie
des alertes locales.

## Conclusion

La simulation valide la faisabilité fonctionnelle
d'un système wearable connecté capable de détecter
des anomalies et de transmettre les informations
à distance en temps réel.

## Simulation interactive Wokwi

Le prototype Smart Vest PowerLift V2 est disponible
en simulation sur Wokwi.

[Lancer la simulation Smart Vest PowerLift V2](https://wokwi.com/projects/482695449899535361)

La simulation permet de tester les capteurs, les
alertes visuelles et sonores ainsi que la
communication MQTT avec HiveMQ.

## Captures et validation expérimentale en simulation

### 1. Fonctionnement normal
![Etat normal](captures/01_Etat_normal.png)

### 2. Alerte posturale
![Alerte posturale](captures/02_Alerte_posturale.png)

### 3. Alerte cardiaque - 180 BPM
![Alerte cardiaque](captures/03_Alerte_cardiaque.png)

### 4. Alerte thermique - 40°C
![Alerte thermique](captures/04_Alerte_thermique.png)

### 5. Réception MQTT - Etat normal
![MQTT normal](captures/05_MQTT_Normal.png)

### 6. Réception MQTT - Etat alerte
![MQTT alerte](captures/06_MQTT_Alerte.png)

