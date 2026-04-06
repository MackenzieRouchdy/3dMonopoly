extends Node

# TestSimulateur.gd
# Lance les étapes avec un délai pour simuler le réseau

@export var delai : float = 3  # secondes entre chaque étape

func _ready():
	
	return  
	
	Global.my_client_id = 1
	Global.joueurs = [1, 99]
	Global.positions_joueurs = {1: 0, 99: 0}
	Global.proprietes_joueurs = {}
	
	await get_tree().create_timer(0.5).timeout
	await _simuler_partie()

func _simuler_partie():
	print("=== DEBUT SIMULATION ===")
	
	# 1. Simuler GAME_STARTED
	print("[SIM] GAME_STARTED")
	Reseau.jeu_demarre.emit({
		"matchID": 42,
		"nombre_tour": 10,
		"mapID": 1,
		"moneyStart": 1500,
		"currentClientID": Global.my_client_id  # commence par toi
	})
	await get_tree().create_timer(delai).timeout

	# 2. Simuler DICE_ROLLED (ton tour)
	print("[SIM] DICE_ROLLED - ton tour")
	Reseau.des_lances.emit({
		"clientID": Global.my_client_id,
		"dice1": 3,
		"dice2": 4,
		"card": 100
	})
	await get_tree().create_timer(delai * 2).timeout  # laisser l'animation

	# 3. Simuler END_TURN
	print("[SIM] END_TURN")
	Reseau.fin_tour.emit(Global.my_client_id)
	await get_tree().create_timer(delai).timeout

	# 4. Simuler TURN_CHANGED vers joueur 2
	print("[SIM] TURN_CHANGED -> joueur 2")
	Reseau.tour_change.emit(99)  # 99 = joueur adverse fictif
	await get_tree().create_timer(delai).timeout

	# 5. Simuler DICE_ROLLED (tour joueur 2)
	print("[SIM] DICE_ROLLED - joueur 2")
	Reseau.des_lances.emit({
		"clientID": 99,
		"dice1": 2,
		"dice2": 2,
		"card": -1
	})
	await get_tree().create_timer(delai * 2).timeout

	# 6. Simuler END_TURN joueur 2
	print("[SIM] END_TURN joueur 2")
	Reseau.fin_tour.emit(99)
	await get_tree().create_timer(delai).timeout

	# 7. Retour à ton tour
	print("[SIM] TURN_CHANGED -> retour à toi")
	Reseau.tour_change.emit(Global.my_client_id)

	print("=== FIN SIMULATION 2 TOURS ===")
