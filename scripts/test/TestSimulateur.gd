# TestSimulateur.gd
extends Node

@export var delai_intro : float = 12.0 

func _ready():
	#return
	print("🚀 [SIM] Initialisation du test avec structure complète...")
	_lancer_test_propriete()

func _lancer_test_propriete():
	# 1. Attente de la fin de la cinématique
	await get_tree().create_timer(delai_intro).timeout
	
	# 2. Config des données globales (Indispensable pour Global.lobby_players)
	Global.my_client_id = 1
	Global.current_match_id = 123
	Global.lobby_players = [
		{"clientID": 1, "username": "Testeur_Immobilier"},
		{"clientID": 99, "username": "Adversaire"}
	]
	
	var game_scene = get_tree().current_scene
	print("🎬 [SIM] Scène détectée : ", game_scene.name)

	# 3. INITIALISATION DU JEU (Setup pions, positions et labels money)
	if game_scene.has_method("_on_jeu_demarre"):
		print("✅ [SIM] Appel de _on_jeu_demarre")
		game_scene._on_jeu_demarre()
	
	await get_tree().create_timer(1.0).timeout

	# 4. ATTRIBUTION DU TOUR (Setup current_player_id et my_turn)
	if game_scene.has_method("_on_tour_change"):
		print("👑 [SIM] Appel de _on_tour_change pour Joueur 1")
		game_scene._on_tour_change(1)

	await get_tree().create_timer(1.0).timeout

	# 5. LANCEMENT DES DÉS ET DÉPLACEMENT (Vers Rue de Vaugirard - Case 6)
	print("🏃 [SIM] Appel de _on_des_lances (2+4 = Case 6)")
	if game_scene.has_method("_on_des_lances"):
		game_scene._on_des_lances({
			"clientID": 1,
			"dice1": 2,
			"dice2": 3,
			"card": -1
		})

	# 6. VÉRIFICATION
	await get_tree().create_timer(5.0).timeout
	print("[SIM_CHECK] Le pion doit être sur la case 6 et le popup d'achat ouvert.")
