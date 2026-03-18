# BuyPropertyPopup.gd
# À attacher sur le nœud racine : BuyPropertyPopup (Panel)

extends Panel

# ────────────────────────────────────────
# Références aux nœuds (chemins exacts basés sur ta capture)

@onready var banderole_color: ColorRect = $Banderole_color

@onready var nom_label: Label = $BuyPropertyPopup/MarginContainer/VBoxContainer/Header/Nom
@onready var buy_price_label: Label = $BuyPropertyPopup/MarginContainer/VBoxContainer/PriceBlock/BuyPrice

@onready var price1_label: Label = $BuyPropertyPopup/MarginContainer/VBoxContainer/RentTable/MarginContainer/Hbox/GridContainer/Price1
@onready var price2_label: Label = $BuyPropertyPopup/MarginContainer/VBoxContainer/RentTable/MarginContainer/Hbox/GridContainer/Price2
@onready var price3_label: Label = $BuyPropertyPopup/MarginContainer/VBoxContainer/RentTable/MarginContainer/Hbox/GridContainer/Price3
@onready var price4_label: Label = $BuyPropertyPopup/MarginContainer/VBoxContainer/RentTable/MarginContainer/Hbox/GridContainer/Price4
@onready var price5_label: Label = $BuyPropertyPopup/MarginContainer/VBoxContainer/RentTable/MarginContainer/Hbox/GridContainer/Price5
@onready var price6_label: Label = $BuyPropertyPopup/MarginContainer/VBoxContainer/RentTable/MarginContainer/Hbox/GridContainer/Price6

@onready var house_price_label: Label = $BuyPropertyPopup/MarginContainer/VBoxContainer/HouseHotelPrice/HousePrice
@onready var hotel_price_label: Label = $BuyPropertyPopup/MarginContainer/VBoxContainer/HouseHotelPrice/HotelPrice


# ────────────────────────────────────────
# Fonction principale à appeler depuis l'extérieur
# Exemple d'appel :
# popup.update_property(Color(0.55,0.18,0.18), "Boulevard de Belleville", 60, 2, 10, 30, 90, 160, 250, 50, 50)

func update_property(
	banderole_color_val: Color,
	nom: String,
	buy_price: int,
	price1: int,   # Loyer de base
	price2: int,   # 1 maison
	price3: int,   # 2 maisons
	price4: int,   # 3 maisons
	price5: int,   # 4 maisons
	price6: int,   # Hôtel
	house_price: int,
	hotel_price: int
) -> void:
	
	# Bande de couleur du quartier
	banderole_color.modulate = banderole_color_val
	
	# Nom de la propriété
	nom_label.text = nom.to_upper()
	
	# Prix d'achat
	buy_price_label.text = "PRIX : " + str(buy_price) + " M"
	
	# Loyers (les valeurs à droite dans la grille)
	price1_label.text = str(price1) + " M"
	price2_label.text = str(price2) + " M"
	price3_label.text = str(price3) + " M"
	price4_label.text = str(price4) + " M"
	price5_label.text = str(price5) + " M"
	price6_label.text = str(price6) + " M"
	
	# Prix maison et hôtel
	house_price_label.text = "Maison : " + str(house_price) + " M"
	hotel_price_label.text = "Hôtel : " + str(hotel_price) + " M"


# ────────────────────────────────────────
# Test automatique au démarrage (supprime ou commente en production)
func _ready() -> void:
	update_property(
		Color(0.35, 0.18, 0.18),           # exemple couleur marron-rougeâtre
		"Boulevard de Belleville",
		60,
		2,   # base
		10,  # 1 maison
		30,  # 2
		90,  # 3
		160, # 4
		250, # hôtel
		50,
		50
	)
