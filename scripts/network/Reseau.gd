extends Node

# --- Config ---
var socket := WebSocketPeer.new()
var url = "127.0.0.1" # Mettre ip serv placeholder pour l'instant


signal login_reussi #signal pour confirmer la connexion

func _ready():
	# Tentative de connection
	var err = socket.connect_to_url(url)
	if err != OK:
		print("Impossible d'initier la connexion : ", err)

func _process(_delta):
	# 1. Indispensable : On poll le socket à chaque frame
	socket.poll()
	
	var state = socket.get_ready_state()
	
	if state == WebSocketPeer.STATE_OPEN:
		# 2. Vérifier si des messages sont arrivés
		while socket.get_available_packet_count() > 0:
			var packet = socket.get_packet()
			_on_data_received(packet)

# --- ENVOI ---
func send_data(data: Dictionary):
	if socket.get_ready_state() != WebSocketPeer.STATE_OPEN:
		print("Erreur : Socket non connecté.")
		return
		
	var json_string = JSON.stringify(data)
	socket.send_text(json_string)
	print("Envoi : ", json_string)

# --- RÉCEPTION ET ROUTAGE ---
func _on_data_received(packet: PackedByteArray):
	var text = packet.get_string_from_utf8()
	var msg = JSON.parse_string(text)
	
	if msg == null:
		print("Erreur : JSON invalide reçu.")
		return
		
	print("Reçu du serveur : ", msg)

	# Logique du "Handler" avec un match (switch)
	var mainID = msg.get("mainID", -1)
	var subID = msg.get("subID", -1)
	var erreur = msg.get("erreur", false)
	
	match mainID:
		1: # Authentification
			_handle_auth(subID, erreur, msg.get("data", {}))
		2: # Lobby
			_handle_lobby(subID, erreur, msg.get("data", {}))
		_:
			print("ID de message inconnu : ", mainID)

# --- HANDLERS SPÉCIFIQUES ---
func _handle_auth(subID: int, erreur: bool, data: Dictionary):
	if subID == 1: # LOGIN
		if not erreur:
			Global.my_client_id = data.get("clientID", 0)
			print("Authentification réussie ! ID : ", Global.my_client_id)
			login_reussi.emit()
		else:
			print("Erreur d'auth : ", data.get("messageErreur", "Inconnue"))

func _handle_lobby(subID: int, erreur: bool, data: Dictionary):
	# Logique pour rejoindre/créer un lobby ici
	pass
