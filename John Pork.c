/*
    SDR Control Panel

    Controls:
      A0 - Volume Slider
      A1 - RF Gain
      A2 - AF Gain
      A3 - Fine Tune
      A4 - Coarse Tune

    Output example:

    VOL:512
    RFG:740
    AFG:310
    FINE:485
    COARSE:902
*/

const byte VOL_PIN     = A0;
const byte RFGAIN_PIN  = A1;
const byte AFGAIN_PIN  = A2;
const byte FINE_PIN    = A3;
const byte COARSE_PIN  = A4;

int lastVol = -1;
int lastRF = -1;
int lastAF = -1;
int lastFine = -1;
int lastCoarse = -1;

const int threshold = 4;    

void setup()
{
    Serial.begin(115200);v
}

void sendValue(const char *name, int value)
{
    Serial.print(name);
    Serial.print(':');
    Serial.println(value);
}

void loop()
{
    int vol    = analogRead(VOL_PIN);
    int rf     = analogRead(RFGAIN_PIN);
    int af     = analogRead(AFGAIN_PIN);
    int fine   = analogRead(FINE_PIN);
    int coarse = analogRead(COARSE_PIN);

    if (abs(vol-lastVol) > threshold)
    {
        sendValue("VOL", vol);
        lastVol = vol;
    }

    if (abs(rf-lastRF) > threshold)
    {
        sendValue("RFG", rf);
        lastRF = rf;
    }

    if (abs(af-lastAF) > threshold)
    {
        sendValue("AFG", af);
        lastAF = af;
    }

    if (abs(fine-lastFine) > threshold)
    {
        sendValue("FINE", fine);
        lastFine = fine;
    }

    if (abs(coarse-lastCoarse) > threshold)
    {
        sendValue("COARSE", coarse);
        lastCoarse = coarse;
    }

    delay(10);
}