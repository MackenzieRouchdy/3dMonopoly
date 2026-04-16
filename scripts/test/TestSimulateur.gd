# TestSimulateur.gd
extends Node

@export var delai_moyen : float = 2.0
@export var delai_long : float = 5.0 

func _ready():
	Global.my_client_id = 1
	Global.joueurs = [1, 99]
	Global.lobby_players = [
		{"clientID": 1,  "username": "AAAAAA"},
		{"clientID": 99, "username": "DDDDDD"}
	]
	
	await get_tree().create_timer(1.0).timeout
	await _simuler_partie_test_loyer()

func _simuler_partie_test_loyer():
	print("=== DÉBUT TEST LOYER (CIBLE : 30 M) ===")

	# --- TOUR 1 : JOUEUR 1 ACHÈTE ---
	print("\n[SIM] --- TOUR 1 : JOUEUR 1 ---")
	Reseau.tour_change.emit(1)
	await get_tree().create_timer(delai_moyen).timeout
	
	print("[SIM] J1 arrive sur la case 6")
	Reseau.des_lances.emit({ "dice1": 1, "dice2": 5, "card": -1 })
	await get_tree().create_timer(delai_long).timeout 
	await get_tree().create_timer(delai_moyen).timeout
	
	print("[SIM] J1 achète la Rue de Vaugirard (ID 6)")
	Reseau.propriete_achetee.emit(1, 6)
	await get_tree().create_timer(delai_moyen).timeout
	
	Reseau.fin_tour.emit(1)
	await get_tree().create_timer(delai_moyen).timeout

	# --- TOUR 2 : JOUEUR 99 ARRIVE ---
	print("\n[SIM] --- TOUR 2 : JOUEUR 99 ---")
	Reseau.tour_change.emit(99)
	await get_tree().create_timer(delai_moyen).timeout
	
	# CRITIQUE : On construit LA MAISON AVANT qu'il ne lance les dés
	print("[SIM] CONSTRUCTION D'UNE MAISON SUR LA CASE 6 (LOYER CENSÉ PASSER À 30)")
	
	Reseau.maison_construite.emit({ "propertyID": 6, "totalHouses": 5 })
	await get_tree().create_timer(delai_moyen).timeout # On laisse le temps au Global de se mettre à jour
	
	print("[SIM] J99 lance 2+4 -> Tombe sur la case 6 (avec 1 maison)")
	Reseau.des_lances.emit({ "dice1": 2, "dice2": 4, "card": -1 })
	
	# --- VÉRIFICATION ATTENDUE DANS TES LOGS ---
	# Ton script GameScene va appeler get_rent(6, 1, 0, 6)
	# GameData dit pour l'ID 6 : rent_base = 6, rent_1h = 30.
	# Tu devrais voir : "DEBUG MONEY: Joueur 99 reçoit -30"
	# -------------------------------------------

	await get_tree().create_timer(delai_long).timeout 
	Reseau.fin_tour.emit(99)

	print("\n=== FIN DU TEST LOYER ===")
