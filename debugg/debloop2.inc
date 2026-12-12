if(debugon){
  int A0L = analogRead(A0);
  int A1C = analogRead(A1);
  int A2R = analogRead(A2);

  Serial.print(" A0L: ");
  Serial.print(A0L);
  Serial.print(" | A1C: ");
  Serial.print(A1C);
  Serial.print(" | A2R: ");
  Serial.print(A2R);

  Serial.print("|-----| L: ");
  Serial.print(L);

  Serial.print(" | C: ");
  Serial.print(C);

  Serial.print(" | R: ");
  Serial.print(R);

  Serial.print("|-----| Sum =");
  Serial.print(sum);

  Serial.print("| error=");
  Serial.println(error);

   Serial.print("| d=");
  Serial.println(ultras.distance());

  delay(200);
  return;
}
