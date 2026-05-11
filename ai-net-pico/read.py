import time
import rp2
from machine import Pin

AINET_in = Pin(0, Pin.IN) 
               


# @rp2.asm_pio()
# def read():
#     wait(1, pin, 0)

#     set(x, 0)

#     label("start")
#     jmp(pin, "high")

#     mov(isr, x)
#     push()
#     jmp("wrap")

#     label("high")
#     jmp(x_dec, "start")

#     label("wrap")
#     wrap()

@rp2.asm_pio()
def read():
    wait(0, pin, 0)

    set(x, 0)

    label("start")
    jmp(pin, "high")

    mov(isr, x)
    push()
    jmp("wrap")

    label("high")
    jmp(x_dec, "start")

    label("wrap")
    wrap()


sm = rp2.StateMachine(0, read, freq=80000000, in_base=AINET_in)

raw = sm.get()

print(0xFFFFFFFF - raw)