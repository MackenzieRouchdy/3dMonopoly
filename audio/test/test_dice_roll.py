import pygame

import time

import random

pygame.init()

pygame.mixer.init()

roll_sound = pygame.mixer.Sound("step5.wav")

stop_sound = pygame.mixer.Sound("step1.wav")

double_sound = pygame.mixer.Sound("step2.wav")  # son spécial

# 🎲 générer les dés

dice1 = random.randint(1, 6)

dice2 = random.randint(1, 6)

print("Dice:", dice1, dice2)

# 🎧 dice roll

delay = 0.04

for i in range(10):

    roll_sound.play()

    time.sleep(delay)

    delay += 0.01

# 🛑 stop

time.sleep(0.05)

stop_sound.play()

# ✨ double ?

if dice1 == dice2:

    time.sleep(0.1)

    double_sound.play()

    print("DOUBLE!")

time.sleep(1)







#func play_dice_roll():
#   var delay = 0.02
    
#   for i in range(20):
#       $AudioStreamPlayer.pitch_scale = randf_range(0.95, 1.05)
#       $AudioStreamPlayer.play()
        
#       await get_tree().create_timer(delay).timeout
#       delay += 0.005
    
    # dernier impact (stop)
#   await get_tree().create_timer(0.1).timeout
#   $AudioStreamPlayer.pitch_scale = 1.0
#   $AudioStreamPlayer.play()
#