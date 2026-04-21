extends Control

@onready var username_input = %PseudoEdit
@onready var password_input = %PasswordEdit
@onready var error_label: Label = get_node_or_null("../../Error")

func _ready():
	Reseau.register_reussi.connect(_on_register_confirme)
	Reseau.register_echec.connect(_on_register_echec)
	if error_label:
		error_label.text= ""

func _on_btn_create_account_pressed():
	var username = username_input.text.strip_edges()
	var password = password_input.text 

	if username == "":
		print("Erreur locale : Le pseudo est vide !")
		# if error_label: error_label.text = "Le pseudo est obligatoire"
		return
	Global.my_username = username

	# 2. Construction du JSON selon le protocole #NET-01 (MainID 1, SubID 3)
	var request_data = {
		"mainID": 1,
		"subID": 3,
		"clientID": Global.my_client_id,
		"data": {
			"username": username,
			"password": password
		}
	}
	
	#test de debug
	print("JSON prêt à l'envoi : ", JSON.stringify(request_data))
	# 3. Envoi via le Singleton Reseau
	Reseau.send_data(request_data)

func _on_register_confirme():

	print("Mon ID : ", Global.my_client_id)
	var err = get_tree().change_scene_to_file("res://main_menu_v2.tscn")
	if err != OK:
		push_error("Erreur changement de scène : " + str(err))
	
	
func _on_register_echec():
	error_label.text= "NOM D UTILISATEUR DÉJÀ UTILISÉ"
