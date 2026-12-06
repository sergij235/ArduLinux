#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>
#include <util/atomic.h>

volatile uint32_t ticks = 0;

ISR(TIMER0_COMPA_vect) {
    ticks = ticks + 1;
}

void timer_init() {
    // CTC mode
    TCCR0A = (1 << WGM01);
    TCCR0B = (1 << CS01) | (1 << CS00);
    OCR0A = 249; //1 time per ms
    TIMSK0 = (1 << OCIE0A);
    sei();
}

void thread1(){
    PORTB |= (1 << PORTB5); // HIGH
}

void thread2(){
    PORTB &= ~(1 << PORTB5); // LOW
}

int main() {
    uint32_t last_switch = 0;
    bool state = false;
    timer_init();

    DDRB |= (1 << DDB5);    // output mode for port B5
    while (1) {
        uint32_t now;

        ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
            now = ticks;
        }

        if (now - last_switch >= 500) {
            last_switch = now;
            state = !state;
            
            if(state)
                thread1();
            else
                thread2();
        }
    }
}