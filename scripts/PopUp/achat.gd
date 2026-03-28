# BuyPropertyPopup.gd
# À attacher sur le nœud racine : BuyPropertyPopup (Panel)

extends Panel

# ────────────────────────────────────────
# Références aux nœuds (chemins corrigés)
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
# Fonction principale : on passe uniquement l'ID de la case
func show_property(case_id: int) -> void:
	var property = GameData.PROPERTIES.get(case_id)
	
	if property == null or property.type != "property":
		push_error("BuyPropertyPopup: Case " + str(case_id) + " n'est pas une propriété valide")
		queue_free()
		return
	
	# Mise à jour de la bande de couleur
	banderole_color.modulate = property.color
	
	# Nom de la propriété
	nom_label.text = property.name.to_upper()
	
	# Prix d'achat
	buy_price_label.text = "PRIX : " + str(property.price) + " M"
	
	# Loyers
	price1_label.text = str(property.rent_base) + " M"
	price2_label.text = str(property.rent_1h) + " M"
	price3_label.text = str(property.rent_2h) + " M"
	price4_label.text = str(property.rent_3h) + " M"
	price5_label.text = str(property.rent_4h) + " M"
	price6_label.text = str(property.rent_hotel) + " M"
	
	# Prix de construction
	house_price_label.text = "Maison : " + str(property.house_cost) + " M"
	hotel_price_label.text = "Hôtel : " + str(property.hotel_cost) + " M"


# ────────────────────────────────────────
# Test (à commenter en production)
func _ready() -> void:
	hide()
	#show_property(39)   # Test avec Rue de la Paix
