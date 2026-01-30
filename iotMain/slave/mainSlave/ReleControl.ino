
void ReleControl(int ReleNumber, int state) {

  if (ReleNumber == 1) {
    digitalWrite(rele1, state);
    ReleState1 = state;
    if (state == 1) setButtonState(0, true);   // OUT1 روشن
    if (state == 0) setButtonState(0, false);  // OUT1 روشن
  }

  if (ReleNumber == 2) {
    digitalWrite(rele2, state);
    ReleState2 = state;
    if (state == 1) setButtonState(1, true);   // OUT1 روشن
    if (state == 0) setButtonState(1, false);  // OUT1 روشن
  }

  if (ReleNumber == 3) {
    digitalWrite(rele3, state);
    ReleState3 = state;
    if (state == 1) setButtonState(2, true);   // OUT1 روشن
    if (state == 0) setButtonState(2, false);  // OUT1 روشن
  }

  if (ReleNumber == 4) {
    digitalWrite(rele4, state);
    ReleState4 = state;
    if (state == 1) setButtonState(3, true);   // OUT1 روشن
    if (state == 0) setButtonState(3, false);  // OUT1 روشن
  }
}