
void ReleControl(int ReleNumber, int state) {

  if (ReleNumber == 1) {
    digitalWrite(rele1, state);
    ReleState1 = state;
  }

  if (ReleNumber == 2) {
    digitalWrite(rele2, state);
    ReleState2 = state;
  }

  if (ReleNumber == 3) {
    digitalWrite(rele3, state);
    ReleState3 = state;
  }

  if (ReleNumber == 4) {
    digitalWrite(rele4, state);
    ReleState4 = state;
  }
}