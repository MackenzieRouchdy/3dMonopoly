extends Node
#
var lvl_fx_settings
var lvl_music_settings

const SOUNDS = {
	## ── 1. Gameplay principal ──
	## Dés
	"dice_roll": 
		preload("res://assets/sounds/game/dice_roll.mp3"),
	"dice_stop": 
		preload("res://assets/sounds/game/dice_stop.mp3"),
	"dice_double": 
		preload("res://assets/sounds/game/dice_double.mp3"),
	#
	## Déplacement
	"step": 
		preload("res://assets/sounds/game/step.mp3"),
	"step_final": 
		preload("res://assets/sounds/game/step_final.mp3")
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
		await get_tree().create_timer(0.14).timeout   # délai entre chaque pas (~ rapide)
	
	# 2. Joue le son final "step_final" sur la dernière case
	await get_tree().create_timer(0.14).timeout
	play("step_final", -7.0, 1.0)
