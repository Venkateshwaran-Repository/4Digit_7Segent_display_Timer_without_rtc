#include <stdint.h>

// 1. வன்பொருள் பின்கள் வரையறை
const uint8_t segmentPins[7] = { 2U, 3U, 4U, 5U, 6U, 7U, 8U }; 
const uint8_t digitPins[4]   = { 9U, 10U, 11U, 12U }; 

// புதிய புள்ளி (Decimal Point) பின்
const uint8_t dpPin = A0; 

const uint8_t digitPatterns[10] = {
    0x3FU, 0x06U, 0x5BU, 0x4FU, 0x66U, 0x6DU, 0x7DU, 0x07U, 0x7FU, 0x6FU
};

uint8_t currentHours   = 12U; 
uint8_t currentMinutes = 18U;  
uint32_t lastMinuteUpdate = 0U;

uint8_t displayBuffer[4] = {1U, 2U, 1U, 8U}; 

void updateDisplayBuffer() {
    displayBuffer[0] = currentHours / 10U;     
    displayBuffer[1] = currentHours % 10U;     
    displayBuffer[2] = currentMinutes / 10U;   
    displayBuffer[3] = currentMinutes % 10U;   
}

void setup() {
    Serial.begin(9600);
    
    // செக்மென்ட் மற்றும் புள்ளி பின்னை OUTPUT ஆக மாற்றுதல்
    for (uint8_t i = 0U; i < 7U; ++i) {
        pinMode(segmentPins[i], OUTPUT);
    }
    pinMode(dpPin, OUTPUT); 
    
    // டிஜிட் பின்களை OUTPUT ஆக மாற்றி OFF செய்தல்
    for (uint8_t i = 0U; i < 4U; ++i) {
        pinMode(digitPins[i], OUTPUT);
        digitalWrite(digitPins[i], HIGH); 
    }
    
    updateDisplayBuffer();
}

void processSerialTime() {
    if (Serial.available() >= 4) {
        char h1 = Serial.read();
        char h2 = Serial.read();
        char m1 = Serial.read();
        char m2 = Serial.read();

        if (h1 >= '0' && h1 <= '2' && m1 >= '0' && m1 <= '5') {
            currentHours = (uint8_t)((h1 - '0') * 10U + (h2 - '0'));
            currentMinutes = (uint8_t)((m1 - '0') * 10U + (m2 - '0'));
            
            if (currentHours > 23U) currentHours = 0U;
            
            lastMinuteUpdate = millis(); 
            updateDisplayBuffer();
        }
    }
}

// Multiplexing Function (புள்ளிக்கான லாஜிக் சேர்க்கப்பட்டுள்ளது)
void multiplexDisplay() {
    for (uint8_t digit = 0U; digit < 4U; ++digit) {
        
        // 1. அனைத்தையும் அணைத்தல்
        for (uint8_t i = 0U; i < 4U; ++i) {
            digitalWrite(digitPins[i], HIGH);
        }

        // 2. எண்களுக்கான செக்மென்ட்களை செட் செய்தல்
        uint8_t pattern = digitPatterns[displayBuffer[digit]];
        for (uint8_t i = 0U; i < 7U; ++i) {
            const uint8_t bitStatus = (uint8_t)((pattern >> i) & 1U);
            digitalWrite(segmentPins[i], bitStatus);
        }

        // 3. புள்ளி (Decimal Point) லாஜிக்
        // digit == 1U என்பது இரண்டாவது டிஜிட் (Hours). அங்கு மட்டும் புள்ளி எரிய வேண்டும்.
        if (digit == 1U) {
            digitalWrite(dpPin, HIGH); // புள்ளி ON
        } else {
            digitalWrite(dpPin, LOW);  // மற்ற இடங்களில் புள்ளி OFF
        }

        // 4. தற்போதைய டிஜிட்டை மட்டும் ஆன் செய்தல்
        digitalWrite(digitPins[digit], LOW);

        // 5. காத்திருப்பு
        delay(2); 
    }
}

void loop() {
    processSerialTime(); 
    
    uint32_t currentMillis = millis();
    if ((currentMillis - lastMinuteUpdate) >= 60000U) { 
        lastMinuteUpdate = currentMillis;
        currentMinutes++;
        
        if (currentMinutes >= 60U) {
            currentMinutes = 0U;
            currentHours++;
            
            if (currentHours >= 24U) {
                currentHours = 0U;
            }
        }
        updateDisplayBuffer(); 
    }
    
    multiplexDisplay(); 
}