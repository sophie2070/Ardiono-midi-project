int audioOutput = 8;

float currentNote = 0;
int currentInterval = 0;
float value = 440;

float BPMInMiliSeconds;

float bpm = 130;

//set the amount of semitone steps from A4 (440hz)
//this plays Ivann polka (Miku)
int myTune[] = {9,4,9,9,11,12,12,9,9,9,9,12,11,7,7,11,12,9,9,9,9,4,9,9,11,12,9,9,9,9,12,16,16,16,14,12,12,11,12,9,9,9,9,16,16,14,12,11,9,9,9,9,11,14,14,14,14,12,12,11,11,12,9,9,9,12,16,16,14,12,11,7,7,7,11,11,14,14,14,14,12,12,11,11,12,9,9,9};
//set notelenght in 16nth notes
//this plays Ivann polka (Miku)
int myTuneIntervals[] = {2,4,4,6,2,2,2,2,2,4,2,2,4,4,4,4,4,4,4,2,2,4,4,4,2,4,2,4,2,2,2,2,2,2,2,2,2,4,4,4,4,2,2,4,4,4,4,4,2,4,2,2,2,2,2,2,2,2,2,2,2,4,2,2,6,2,4,4,4,4,4,4,2,2,2,2,2,2,2,2,2,2,2,2,4,2,8,2};


void setup() {
  Serial.begin(9600);
  pinMode(audioOutput, OUTPUT);
  Serial.println(CalculateInterval(7));
}

void loop() {
  PlaySong();
}


//play the selected song
void PlaySong() {
  for (int i = 0; i < 88; i++) {
    currentNote = CalculatePitch(myTune[i]);
    currentInterval = CalculateInterval(myTuneIntervals[i]);
    tone(audioOutput, currentNote);
    delay(currentInterval);
    Serial.println(currentNote, currentInterval);
    noTone(audioOutput);
  }
  noTone(6);
}

//calculate how many miliseconds a single 16nth note is at the current bpm(the -4.3 is roughly the time it takes the system to catch up again(NOTE!: the bpm wont be 100% accurate))
float CalculateInterval(int noteLenght) {
  BPMInMiliSeconds = (60000 / bpm / 2 / 2 / 2 - 4.3);
  return (BPMInMiliSeconds * noteLenght);
}

//calculate how high the pitch is using A4 (440HZ) as a base note
float CalculatePitch(int step)
{
  value = 440;

  if (step == 0)
  {
    return value;
  }

  if(step < 0)
  {
    for (int i = 0; i > step; i--) {
    value *= 0.95946;
    }
  }

  if(step > 0)
  {
    for (int i = 1; i <= step; i++)
    {
      value *= 1.05946;
    }
  }
  return value;
}

//performs an upwards slide in pitch with the given parameters
void AudioSlide(int from, int to, int speed)
{
  for (int i = from; i <= to; i++)
  {
    tone(audioOutput, i);
    delay(speed);
  }
}