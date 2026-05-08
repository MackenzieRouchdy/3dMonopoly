# EndGameScreen.gd
# Écran de fin de partie "Banquet de la Victoire".
# Instancié et ajouté dynamiquement par GameScene._on_jeu_termine().
#
# Contenu :
#   - Overlay sombre animé
#   - Titre de victoire (ton ou sur le fil)
#   - Nom + rang du gagnant
#   - Leaderboard complet (classement_final)
#   - Stats : loyer total encaissé, passages en prison
#   - Pluie de billets 2D
#   - Message humoristique pour les perdants
#   - Bouton "Retour au menu"

extends CanvasLayer

# ── Données injectées par GameScene ──────────────────────────────────────────
var winner_id  : int   = -1
var classement : Array = []
var scene_ref  : Node  = null   # référence à GameScene pour get_username()

# ── Constantes visuelles ──────────────────────────────────────────────────────
const BILL_COLORS : Array = [
	Color(0.13, 0.60, 0.20),   # billet vert
	Color(0.85, 0.70, 0.10),   # doré
	Color(0.20, 0.50, 0.80),   # bleu
]
const BILL_COUNT   : int   = 40
const FONT_TITLE   : int   = 52
const FONT_SUB     : int   = 30
const FONT_BODY    : int   = 22
const FONT_SMALL   : int   = 17

const LOSER_MESSAGES : Array = [
	"Ne vous inquiétez pas, le Parking Gratuit reste ouvert... pour pleurer.",
	"Consolation : vous avez enrichi quelqu'un. C'est du bénévolat fiscal.",
	"La prochaine fois, achetez au moins une gare. Une seule.",
	"Statistiquement, vous avez nourri l'économie mondiale. Merci.",
	"Votre patrimoine immobilier : zéro. Votre expérience : précieuse.",
]

# ── Références internes ───────────────────────────────────────────────────────
var _overlay   : ColorRect
var _container : Control
var _bills     : Array = []

# ═════════════════════════════════════════════════════════════════════════════
func _ready() -> void:
	layer = 20   # par-dessus tout

	# ── Overlay sombre ────────────────────────────────────────────────────────
	_overlay = ColorRect.new()
	_overlay.color = Color(0.0, 0.0, 0.0, 0.0)
	_overlay.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	add_child(_overlay)

	# Fade-in de l'overlay
	var fade := _overlay.create_tween()
	fade.tween_property(_overlay, "color:a", 0.82, 0.9).set_trans(Tween.TRANS_QUAD)
	await fade.finished

	# ── Lancer la pluie de billets ────────────────────────────────────────────
	_spawn_bill_rain()

	# ── Conteneur principal centré ────────────────────────────────────────────
	_container = Control.new()
	_container.set_anchors_and_offsets_preset(Control.PRESET_CENTER)
	_container.custom_minimum_size = Vector2(720, 560)
	_container.offset_left   = -360.0
	_container.offset_right  =  360.0
	_container.offset_top    = -280.0
	_container.offset_bottom =  280.0
	_container.modulate = Color(1, 1, 1, 0.0)
	add_child(_container)

	_build_ui()

	# Fade-in du panel
	var panel_fade := _container.create_tween()
	panel_fade.tween_property(_container, "modulate:a", 1.0, 0.5).set_trans(Tween.TRANS_QUAD)


# ═════════════════════════════════════════════════════════════════════════════
func _build_ui() -> void:
	# ── Fond panel arrondi ─────────────────────────────────────────────────
	var bg := _make_panel(Color(0.08, 0.06, 0.04, 0.97))
	_container.add_child(bg)

	# ── Bordure dorée (simulée avec 4 bandes) ─────────────────────────────
	_add_border(_container, Color(1.0, 0.82, 0.1, 0.9), 3)

	var vbox := VBoxContainer.new()
	vbox.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	vbox.offset_left   =  24.0
	vbox.offset_right  = -24.0
	vbox.offset_top    =  20.0
	vbox.offset_bottom = -20.0
	vbox.add_theme_constant_override("separation", 10)
	_container.add_child(vbox)

	# ── Titre principal ────────────────────────────────────────────────────
	var winner_name : String = _get_username(winner_id)
	var victory_margin := _compute_victory_margin()

	var title_text : String
	var title_color : Color
	if victory_margin > 1500:
		title_text  = "🏆  NOUVEAU MAÎTRE DU MONDE"
		title_color = Color(1.0, 0.82, 0.1)
	elif victory_margin > 500:
		title_text  = "🥇  TYRAN DE LA RUE DE LA PAIX"
		title_color = Color(1.0, 0.75, 0.15)
	else:
		title_text  = "🎲  VICTOIRE SUR LE FIL !"
		title_color = Color(0.6, 0.95, 0.4)

	vbox.add_child(_make_label(title_text, FONT_TITLE, title_color, true))

	# ── Sous-titre gagnant ────────────────────────────────────────────────
	vbox.add_child(_make_label(winner_name + "  remporte la partie", FONT_SUB,
		Color(1.0, 1.0, 1.0), false))

	vbox.add_child(_make_separator())

	# ── Acte de propriété — Stats ──────────────────────────────────────────
	vbox.add_child(_make_label("📜  ACTE DE PROPRIÉTÉ", FONT_BODY,
		Color(1.0, 0.82, 0.1), true))

	var stats_grid := GridContainer.new()
	stats_grid.columns = 3
	stats_grid.add_theme_constant_override("h_separation", 28)
	stats_grid.add_theme_constant_override("v_separation", 6)
	vbox.add_child(stats_grid)

	# En-têtes colonnes
	for header in ["Joueur", "Loyer encaissé", "Prisons"]:
		stats_grid.add_child(_make_label(header, FONT_SMALL, Color(0.8, 0.8, 0.8), true))

	# Lignes de joueurs dans l'ordre du classement
	var display_ids : Array = classement if classement.size() > 0 else [winner_id]
	var rank_icons  : Array = ["🥇", "🥈", "🥉", "4️⃣"]
	for i in range(display_ids.size()):
		var pid         : int    = int(display_ids[i])
		var name_str    : String = _get_username(pid)
		var loyer_str   : String = str(Global.loyer_total_percu.get(pid, 0)) + " M"
		var prison_str  : String = str(Global.nb_passages_prison.get(pid, 0)) + "x"
		var row_color   : Color  = Color(1.0, 0.82, 0.1) if pid == winner_id else Color(0.85, 0.85, 0.85)
		var icon        : String = rank_icons[i] if i < rank_icons.size() else "  "

		stats_grid.add_child(_make_label(icon + " " + name_str, FONT_BODY, row_color, false))
		stats_grid.add_child(_make_label(loyer_str,  FONT_BODY, row_color, false))
		stats_grid.add_child(_make_label(prison_str, FONT_BODY, row_color, false))

	vbox.add_child(_make_separator())

	# ── Message humour ────────────────────────────────────────────────────
	if display_ids.size() > 1:
		var loser_msg : String = LOSER_MESSAGES[randi() % LOSER_MESSAGES.size()]
		vbox.add_child(_make_label("💬  " + loser_msg, FONT_SMALL,
			Color(0.55, 0.55, 0.55), false))

	vbox.add_child(_make_separator())

	# ── Bouton retour au menu ──────────────────────────────────────────────
	var btn := Button.new()
	btn.text                     = "Retour au menu principal"
	btn.custom_minimum_size      = Vector2(300, 48)
	btn.add_theme_font_size_override("font_size", FONT_BODY)
	btn.size_flags_horizontal    = Control.SIZE_SHRINK_CENTER
	btn.pressed.connect(_on_return_pressed)
	vbox.add_child(btn)


# ═════════════════════════════════════════════════════════════════════════════
# ── Pluie de billets 2D ───────────────────────────────────────────────────────
func _spawn_bill_rain() -> void:
	var screen := get_viewport().get_visible_rect()
	for i in range(BILL_COUNT):
		var bill        := ColorRect.new()
		bill.color       = BILL_COLORS[i % BILL_COLORS.size()]
		bill.color.a     = 0.85
		bill.size        = Vector2(randf_range(28, 55), randf_range(14, 24))
		var start_x     := randf_range(0, screen.size.x)
		bill.position    = Vector2(start_x, -40.0)
		add_child(bill)
		_bills.append(bill)

		var delay   : float = randf_range(0.0, 2.5)
		var dur     : float = randf_range(3.0, 6.5)
		var end_y   : float = screen.size.y + 60.0
		var rot_end : float = randf_range(-PI * 4, PI * 4)

		var tw := bill.create_tween()
		tw.tween_interval(delay)
		tw.set_parallel(true)
		tw.tween_property(bill, "position:y",  end_y,   dur).set_trans(Tween.TRANS_QUAD)
		tw.tween_property(bill, "rotation",    rot_end, dur).set_trans(Tween.TRANS_SINE)
		tw.tween_property(bill, "position:x",
			start_x + randf_range(-120, 120), dur).set_trans(Tween.TRANS_SINE)


# ═════════════════════════════════════════════════════════════════════════════
# ── Helpers UI ────────────────────────────────────────────────────────────────

func _make_label(text: String, font_size: int, color: Color, bold: bool = false) -> Label:
	var lbl := Label.new()
	lbl.text                        = text
	lbl.add_theme_font_size_override("font_size", font_size)
	lbl.add_theme_color_override("font_color", color)
	lbl.horizontal_alignment        = HORIZONTAL_ALIGNMENT_CENTER
	lbl.autowrap_mode               = TextServer.AUTOWRAP_WORD_SMART
	lbl.size_flags_horizontal       = Control.SIZE_EXPAND_FILL
	return lbl

func _make_panel(color: Color) -> ColorRect:
	var rect := ColorRect.new()
	rect.color = color
	rect.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	return rect

func _make_separator() -> HSeparator:
	var sep := HSeparator.new()
	sep.add_theme_color_override("color", Color(1.0, 0.82, 0.1, 0.35))
	sep.add_theme_constant_override("separation", 6)
	return sep

func _add_border(parent: Control, color: Color, thickness: int) -> void:
	for side in [
		[0, 0, 1, thickness],    # top
		[0, 1, 1, 1 - float(thickness) / parent.size.y if parent.size.y > 0 else 1.0],  # bottom
	]:
		pass
	# Bordure top
	var top := ColorRect.new()
	top.color = color
	top.anchor_left  = 0; top.anchor_right  = 1
	top.anchor_top   = 0; top.anchor_bottom = 0
	top.offset_bottom = float(thickness)
	parent.add_child(top)
	# Bordure bottom
	var bot := ColorRect.new()
	bot.color = color
	bot.anchor_left  = 0; bot.anchor_right  = 1
	bot.anchor_top   = 1; bot.anchor_bottom = 1
	bot.offset_top   = -float(thickness)
	parent.add_child(bot)
	# Bordure left
	var lft := ColorRect.new()
	lft.color = color
	lft.anchor_left  = 0; lft.anchor_right  = 0
	lft.anchor_top   = 0; lft.anchor_bottom = 1
	lft.offset_right = float(thickness)
	parent.add_child(lft)
	# Bordure right
	var rgt := ColorRect.new()
	rgt.color = color
	rgt.anchor_left  = 1; rgt.anchor_right  = 1
	rgt.anchor_top   = 0; rgt.anchor_bottom = 1
	rgt.offset_left  = -float(thickness)
	parent.add_child(rgt)


# ═════════════════════════════════════════════════════════════════════════════
# ── Helpers logique ───────────────────────────────────────────────────────────

func _get_username(client_id: int) -> String:
	if scene_ref and scene_ref.has_method("get_username"):
		return scene_ref.get_username(client_id)
	for p in Global.lobby_players:
		if int(p.get("clientID", -1)) == client_id:
			return p.get("username", "Joueur ?")
	return "Joueur " + str(client_id)

## Calcule l'écart d'argent entre le 1er et le 2e (mesure de la domination).
func _compute_victory_margin() -> int:
	if classement.size() < 2:
		return 9999
	var first_money  : int = Global.loyer_total_percu.get(int(classement[0]), 0)
	var second_money : int = Global.loyer_total_percu.get(int(classement[1]), 0)
	return first_money - second_money

func _on_return_pressed() -> void:
	# Nettoyage stats avant de quitter
	Global.reset_stats()
	get_tree().change_scene_to_file("res://scenes/Menu/main_menu_v2.tscn")
