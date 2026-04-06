# building_manager.gd
# Gère le placement des maisons et hôtels sur le plateau 3D.
#
# Usage depuis sandbox_board.gd ou GameScene.gd :
#   var bm = $BuildingManager
#   bm.init(square_positions)
#   bm.update_buildings(property_id, nb_houses, has_hotel, owner_client_id)
#   bm.clear_property(property_id)
#   bm.clear_all()

extends Node3D

# ── Ressources ──────────────────────────────────────────────────────────────
const HOUSE_SCENE : PackedScene = preload("res://design_raw/3d_models/House/HouseSpawnEffect.tscn")

# ── Couleurs par joueur (index 0–3) ────────────────────────────────────────
const PLAYER_COLORS : Array = [
	Color(0.9, 0.15, 0.15),   # Joueur 0 — Rouge
	Color(0.15, 0.35, 0.9),   # Joueur 1 — Bleu
	Color(0.15, 0.75, 0.25),  # Joueur 2 — Vert
	Color(0.95, 0.80, 0.10),  # Joueur 3 — Jaune
]
const HOTEL_COLOR : Color = Color(0.6, 0.05, 0.05)  # Rouge foncé standard

# ── Échelles ───────────────────────────────────────────────────────────────
const HOUSE_SCALE : Vector3 = Vector3(1.0, 1.0, 1.0)
const HOTEL_SCALE : Vector3 = Vector3(1.8, 1.8, 1.8)  # Hôtel plus grand

# ── État ───────────────────────────────────────────────────────────────────
# { property_id: [Node3D, Node3D, ...] }  — liste des noeuds spawned
var _buildings : Dictionary = {}
var _square_positions : Array[Vector3] = []

# ── Décalages pour placer les maisons côte à côte sur une case ─────────────
# Jusqu'à 4 maisons alignées, offset selon le côté du plateau
const HOUSE_OFFSETS : Array = [
	Vector3(-0.25, 0, 0),
	Vector3(-0.08, 0, 0),
	Vector3( 0.08, 0, 0),
	Vector3( 0.25, 0, 0),
]


# ════════════════════════════ Init ═════════════════════════════════════════

func init(square_positions: Array[Vector3]) -> void:
	_square_positions = square_positions


# ════════════════════════════ API publique ═════════════════════════════════

## Met à jour les bâtiments sur une case.
## [param property_id]     : id de la case (0–39)
## [param nb_houses]       : nombre de maisons (0–4)
## [param has_hotel]       : true si hôtel présent (remplace les maisons)
## [param owner_client_id] : client_id du propriétaire (pour la couleur)
func update_buildings(property_id: int, nb_houses: int, has_hotel: bool, owner_client_id: int) -> void:
	# Nettoyer les anciens bâtiments de cette case
	clear_property(property_id)

	if property_id < 0 or property_id >= _square_positions.size():
		push_error("BuildingManager: property_id invalide : %d" % property_id)
		return

	var base_pos : Vector3 = _square_positions[property_id]
	var color    : Color   = _get_player_color(owner_client_id)

	if has_hotel:
		_spawn_building(property_id, base_pos, HOTEL_SCALE, HOTEL_COLOR, true)
	else:
		for i in range(nb_houses):
			var offset := _get_house_offset(property_id, i)
			_spawn_building(property_id, base_pos + offset, HOUSE_SCALE, color, false)

## Supprime tous les bâtiments d'une case.
func clear_property(property_id: int) -> void:
	if _buildings.has(property_id):
		for node in _buildings[property_id]:
			if is_instance_valid(node):
				node.queue_free()
		_buildings.erase(property_id)

## Supprime tous les bâtiments du plateau.
func clear_all() -> void:
	for pid in _buildings.keys():
		clear_property(pid)


# ════════════════════════════ Fonctions privées ════════════════════════════

func _spawn_building(property_id: int, pos: Vector3, scale_v: Vector3, color: Color, is_hotel: bool) -> void:
	var node := HOUSE_SCENE.instantiate()
	node.position = pos + Vector3(0, 0.1, 0)  # légèrement au-dessus du plateau

	# Appliquer couleur et scale sur le HouseMesh une fois le noeud dans l'arbre
	add_child(node)

	var mesh_node : MeshInstance3D = node.get_node_or_null("HouseMesh")
	if mesh_node:
		mesh_node.scale = scale_v
		# Créer un material avec la bonne couleur
		var mat := StandardMaterial3D.new()
		mat.albedo_color = color
		if is_hotel:
			mat.emission_enabled = true
			mat.emission          = color * 0.3  # légère lueur pour l'hôtel
		mesh_node.material_override = mat

	# Enregistrer le noeud
	if not _buildings.has(property_id):
		_buildings[property_id] = []
	_buildings[property_id].append(node)

func _get_player_color(client_id: int) -> Color:
	# On mappe le client_id à un index 0–3
	# Global.joueurs est un Array des client_ids dans l'ordre de connexion
	var idx : int = 0
	if Global.joueurs.size() > 0:
		idx = Global.joueurs.find(client_id)
		if idx < 0:
			idx = 0
	return PLAYER_COLORS[idx % PLAYER_COLORS.size()]

## Calcule le décalage X/Z pour chaque maison selon le côté de la case.
func _get_house_offset(property_id: int, house_index: int) -> Vector3:
	var raw : Vector3 = HOUSE_OFFSETS[house_index % HOUSE_OFFSETS.size()]
	# Côté 0=Bas/2=Haut : offset en X
	# Côté 1=Gauche/3=Droite : offset en Z
	var side := _get_side(property_id)
	if side == 1 or side == 3:
		return Vector3(0, raw.y, raw.x)  # pivoter l'offset
	return raw

func _get_side(sq: int) -> int:
	if sq <= 10: return 0
	if sq <= 19: return 1
	if sq <= 30: return 2
	return 3
