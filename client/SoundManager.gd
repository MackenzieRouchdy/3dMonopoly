extends Node
#
var lvl_fx_settings
var lvl_music_settings

const SOUNDS = {
	## ── 1. Gameplay principal ──
	## Dés
	"dice_roll": 
		preload("res://assets/sounds/game/dice_roll.mp3"),
		#FAIT
	"dice_stop": 
		preload("res://assets/sounds/game/dice_stop.mp3"),
		#FAIT
	"dice_double": 
		preload("res://assets/sounds/game/dice_double.mp3"),
	#FAIT
	## Déplacement
	"step": 
		preload("res://assets/sounds/game/step.mp3"),
	#FAIT
	"step_final": 
		preload("res://assets/sounds/game/step_final.mp3"),
	#FAiT
	
	
	## CASE
	"card_flip": preload("res://assets/sounds/game/card-flip.mp3"),
	#FAIT
	
	"train": preload("res://assets/sounds/game/bt-train-whistle.mp3"),
	#FAIT
	"coffre": preload("res://assets/sounds/game/Drawer_open.wav.mp3"),
	#FAiT
	"prison": preload("res://assets/sounds/game/prison.mp3"),
	#FAIT
	"compagnie_eau": preload("res://assets/sounds/game/water-splash-9.mp3"),
	#FAIT
	"buy": preload("res://assets/sounds/game/buy_1.mp3"),
	#FAIT
	"dont_buy": preload("res://assets/sounds/game/Enchanting_Table_enchant2.ogg.mp3"),
	#FAIT
	
	"victory": preload("res://assets/sounds/game/victory_6.mp3"),
	
	"defeat": preload("res://assets/sounds/game/defeat.mp3"),
	
	"money_gain": preload("res://assets/sounds/game/kaching-sound-fx.mp3"),
	
	"money_loose": preload("res://assets/sounds/game/Player_hurt3.ogg.mp3"),
	
	"day_start": preload("res://assets/sounds/game/dragon-studio-rooster-crowing-364473.mp3"),
	
	"night_start": preload("res://assets/sounds/game/felix_quinol-cricket-sound-113945.mp3"),
	
	"explosion" : preload("res://assets/sounds/game/Explosion3.ogg.mp3"),
	
	
	"voleur": preload("res://assets/sounds/game/voleur.ogg.mp3"),
	## MENU X MUSIQUE
	
	"music": preload("res://assets/sounds/music/Minecraft.ogg.mp3"),
	
	"clique": preload("res://assets/sounds/ui/Click_stereo.ogg.mp3"),
	
	"clique2": preload("res://assets/sounds/ui/snd_sys_confirm.wav"),
	
	"clique_negatif": preload("res://assets/sounds/ui/error-notification.mp3"),
	
	"depart": preload("res://assets/sounds/game/case_depart.mp3"),
	
	"electricite": preload("res://assets/sounds/game/electricity_us849kj.mp3"),
	
	"loyer": preload("res://assets/sounds/game/propriété.mp3")
	
	
}
#
## ====================== FONCTIONS DE JEU ======================
func play(sound_name: String, volume_db: float = 0.0, pitch_scale: float = 1.0) -> void:
	if not SOUNDS.has(sound_name):
		push_warning("SoundManager: Son non trouvé → " + sound_name)
		return
	
	var audio_player = AudioStreamPlayer.new()
	audio_player.stream = SOUNDS[sound_name]
	audio_player.volume_db = volume_db
	audio_player.pitch_scale = pitch_scale
	add_child(audio_player)
	audio_player.play()
	
	await audio_player.finished
	audio_player.queue_free()

# ====================== SON DES DÉS (avec animation) ======================
func play_dice(dice1: int, dice2: int) -> void:
	# 1. Joue plusieurs sons de lancer pendant l'animation (15 frames ≈ 0.5s à 30fps)
	for i in range(10):                    # On joue 5 sons de roll (ajustable)
		play("dice_roll", -6.0, 0.9 + randf() * 0.2)  # petite variation de pitch
		await get_tree().create_timer(0.15).timeout     # délai entre chaque son (~15 frames total)
	
	# 2. Joue le son d'arrêt des dés
	play("dice_stop", -4.0)
	
	# 3. Si double, joue le son spécial après un petit délai
	if dice1 == dice2:
		await get_tree().create_timer(0.15).timeout
		play("dice_double", -3.0)
		
# ====================== SON DE DÉPLACEMENT DU PION ======================
func play_step(steps: int) -> void:
	if steps <= 0:
		return
	
	# 1. Joue le son "step" plusieurs fois (une fois par case parcourue)
	for i in range(steps - 1):           # steps - 1 fois le son normal
		play("step", -8.0, 0.95 + randf() * 0.15)   # petite variation de pitch
		await get_tree().create_timer(0.3).timeout   # délai entre chaque pas (~ rapide)
	
	# 2. Joue le son final "step_final" sur la dernière case
	await get_tree().create_timer(0.3).timeout
	play("step_final", -7.0, 1.0)

func play_carte_flip() -> void:
	play("card_flip",-8.0, 0.95 + randf() * 0.15)
	
func play_loyer() -> void:
	play("loyer",-8.0, 0.95 + randf() * 0.15)

func play_depart() -> void:
	play("depart",-8.0, 0.95 + randf() * 0.15)

func play_train()->void:
	play("train",-8.0, 0.95 + randf() * 0.15)

func play_voleur()->void:
	play("voleur",-8.0, 0.95 + randf() * 0.15)

func play_coffre()->void:
	play("coffre",-8.0, 0.95 + randf() * 0.15)

func play_electrcite()->void:
	play("electricite",-8.0, 0.95 + randf() * 0.15)

func play_prison()->void:
	play("prison",-8.0, 0.95 + randf() * 0.15)

func play_eau()->void:
	play("compagnie_eau",-8.0, 0.95 + randf() * 0.15)

func play_buy()->void:
	play("buy",-8.0, 0.95 + randf() * 0.15)
	
func play_dontbuy()->void:
	play("dont_buy",-8.0, 0.95 + randf() * 0.15)


func play_clique()->void:
	play("clique",-8.0, 0.95 + randf() * 0.15)


func play_clique2()->void:
	play("clique2",-8.0, 0.95 + randf() * 0.15)


func play_clique_negatif()->void:
	play("clique_negatif",-8.0, 0.95 + randf() * 0.15)
