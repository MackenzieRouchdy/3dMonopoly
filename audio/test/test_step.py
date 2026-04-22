import pygame
import time

pygame.init()
pygame.mixer.init()

sound = pygame.mixer.Sound("step5.wav")

steps = 3

for i in range(steps):
    sound.play()
    time.sleep(0.3)

time.sleep(1)