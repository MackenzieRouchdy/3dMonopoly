#extends Node
#
#var lvl_fx_settings
#var lvl_music_settings
#
#const SOUNDS = {
	## ── 1. Gameplay principal ──
	## Dés
	#"dice_roll_1": preload("res://assets/sounds/game/dice_roll_1.wav"),
	#"dice_roll_2": preload("res://assets/sounds/game/dice_roll_2.wav"),
	#"dice_roll_3": preload("res://assets/sounds/game/dice_roll_3.wav"),
	#"dice_stop": preload("res://assets/sounds/game/dice_stop.wav"),
	#"dice_double": preload("res://assets/sounds/game/dice_double.wav"),
	#
	## Déplacement
	#"step_wood_1": preload("res://assets/sounds/game/step_wood_1.wav"),
	#"step_wood_2": preload("res://assets/sounds/game/step_wood_2.wav"),
	#"step_wood_3": preload("res://assets/sounds/game/step_wood_3.wav"),
	#"move_end_thud": preload("res://assets/sounds/game/move_end_thud.wav"),
	#
	## Argent
	#"money_gain": preload("res://assets/sounds/game/money_gain.wav"),
	#"money_lose": preload("res://assets/sounds/game/money_lose.wav"),
	#"money_transfer": preload("res://assets/sounds/game/money_transfer.wav"),
	#"insufficient_funds": preload("res://assets/sounds/game/insufficient_funds.wav"),
	#
	## Propriétés & Construction
	#"build_magic_start": preload("res://assets/sounds/game/build_magic_start.wav"),
	#"build_materialize": preload("res://assets/sounds/game/build_materialize.wav"),
	#"block_place_wood": preload("res://assets/sounds/game/block_place_wood.wav"),
	#"block_place_stone": preload("res://assets/sounds/game/block_place_stone.wav"),
	#
	## Loyer & Feedback
	#"damage_hit": preload("res://assets/sounds/game/damage_hit.wav"),
	#"player_hurt": preload("res://assets/sounds/game/player_hurt.wav"),
	#"knockback_whoosh": preload("res://assets/sounds/game/knockback_whoosh.wav"),
	#"bounce": preload("res://assets/sounds/game/bounce.wav"),
	#"critical_damage": preload("res://assets/sounds/game/critical_damage.wav"),
	#
	## Cartes & Coffres
	#"card_draw": preload("res://assets/sounds/game/card_draw.wav"),
	#"card_flip": preload("res://assets/sounds/game/card_flip.wav"),
	#"card_magic_reveal": preload("res://assets/sounds/game/card_magic_reveal.wav"),
	#"chest_open": preload("res://assets/sounds/game/chest_open.wav"),
	#"chest_close": preload("res://assets/sounds/game/chest_close.wav"),
	#"reward": preload("res://assets/sounds/game/reward.wav"),
	#
	## Prison
	#"jail_bars_drop": preload("res://assets/sounds/game/jail_bars_drop.wav"),
	#"iron_door_slam": preload("res://assets/sounds/game/iron_door_slam.wav"),
	#"metal_clank": preload("res://assets/sounds/game/metal_clank.wav"),
	#"jail_impact_boom": preload("res://assets/sounds/game/jail_impact_boom.wav"),
	#
	## Faillite
	#"tnt_fuse": preload("res://assets/sounds/game/tnt_fuse.wav"),
	#"tnt_explosion": preload("res://assets/sounds/game/tnt_explosion.wav"),
	#"defeat": preload("res://assets/sounds/game/defeat.wav"),
	#
	## ── 2. Interface Utilisateur ──
	#"ui_click": preload("res://assets/sounds/ui/ui_click.wav"),
	#"ui_confirm": preload("res://assets/sounds/ui/ui_confirm.wav"),
	#"ui_error": preload("res://assets/sounds/ui/ui_error.wav"),
	#"notification": preload("res://assets/sounds/ui/notification.wav"),
	#
	## ── 3. Ambiance ──
	#"day_ambient": preload("res://assets/sounds/ambient/day_ambient.wav"),
	#"birds_loop": preload("res://assets/sounds/ambient/birds_loop.wav"),
	#"night_ambient": preload("res://assets/sounds/ambient/night_ambient.wav"),
	#"crickets_loop": preload("res://assets/sounds/ambient/crickets_loop.wav"),
	#
	## Transitions
	#"day_to_night": preload("res://assets/sounds/ambient/day_to_night.wav"),
	#"night_to_day": preload("res://assets/sounds/ambient/night_to_day.wav"),
	#"rooster": preload("res://assets/sounds/ambient/rooster.wav"),
	#"light_on": preload("res://assets/sounds/ambient/light_on.wav"),
	#
	## Effets additionnels
	#"whoosh_small": preload("res://assets/sounds/effects/whoosh_small.wav"),
	#"whoosh_big": preload("res://assets/sounds/effects/whoosh_big.wav"),
	#"impact_block": preload("res://assets/sounds/effects/impact_block.wav"),
	#"low_rumble": preload("res://assets/sounds/effects/low_rumble.wav"),
	#"magic_sparkle": preload("res://assets/sounds/effects/magic_sparkle.wav"),
	#"enchant_chime": preload("res://assets/sounds/effects/enchant_chime.wav"),
	#
	## Musique
	#"music_victory": preload("res://assets/music/music_victory.mp3"),
	#"music_defeat": preload("res://assets/music/music_defeat.mp3"),
#}
#
## ====================== FONCTIONS DE JEU ======================
#func play(sound_name: String, volume_db: float = 0.0, pitch_scale: float = 1.0) -> void:
	#if not SOUNDS.has(sound_name):
		#push_warning("SoundManager: Son non trouvé → " + sound_name)
		#return
	#
	#var audio_player = AudioStreamPlayer.new()
	#audio_player.stream = SOUNDS[sound_name]
	#audio_player.volume_db = volume_db
	#audio_player.pitch_scale = pitch_scale
	#add_child(audio_player)
	#audio_player.play()
	#
	#await audio_player.finished
	#audio_player.queue_free()
	#
	#
	#
	#
	#
	#
	#
#func play_dice():
	#return
