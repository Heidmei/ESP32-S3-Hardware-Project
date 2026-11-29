void setup(){
  Serial.begin(115200);
  Serial.println("READY")
}

void loop{
  if(Serial.available()>0){
    String command = Serial.readStringUntil('\n');
    command.trim();

    if (command=="STATUS"){
      Serial.println("OK");
    }
  }
}

