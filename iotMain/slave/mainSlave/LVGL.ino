
void setButtonState(uint8_t id, bool state) {
  if (id >= BTN_COUNT) return;

  outputState[id] = state;

  // خروجی واقعی
  // digitalWrite(pin[id], state);

  if (buttonMode == 0) {  // Switch
    if (state)
      lv_obj_add_state(btnObj[id], LV_STATE_CHECKED);
    else
      lv_obj_clear_state(btnObj[id], LV_STATE_CHECKED);
  } else {  // Button
    lv_obj_set_style_bg_color(
      btnObj[id],
      state ? lv_palette_main(LV_PALETTE_GREEN)
            : lv_palette_main(LV_PALETTE_GREY),
      0);
  }
}

void updateClock() {
  static uint32_t last = 0;
  if (millis() - last < 1000) return;
  last = millis();

  if (++second >= 60) {
    second = 0;
    if (++minute >= 60) {
      minute = 0;
      hour = (hour + 1) % 24;
    }
  }
  lv_label_set_text_fmt(labelClock, "%02d:%02d:%02d", hour, minute, second);
}

void btn_event(lv_event_t *e) {
  uint8_t id = (uint32_t)lv_event_get_user_data(e);
  outputState[id] = !outputState[id];
  
  OutSelect = id;
  // اینجا خروجی واقعی رو کنترل کن
  // digitalWrite(pin[id], outputState[id]);
  UiButtonSet = 1;

  if (buttonMode == 0) {  // switch
    lv_obj_add_state(btnObj[id], outputState[id] ? LV_STATE_CHECKED : 0);
  } else {  // button
    lv_obj_set_style_bg_color(btnObj[id],
                              outputState[id] ? lv_palette_main(LV_PALETTE_GREEN) : lv_palette_main(LV_PALETTE_GREY),
                              0);
  }
}

lv_obj_t *create_button(lv_obj_t *parent, uint8_t id, int x, int y, const char *txt) {
  lv_obj_t *btn;

  if (buttonMode == 0) {  // switch
    btn = lv_switch_create(parent);
    lv_obj_set_size(btn, 100, 50);  // سوئیچ بزرگ
  } else {
    btn = lv_btn_create(parent);
    lv_obj_set_size(btn, BTN_W, BTN_H);
  }

  lv_obj_set_pos(btn, x, y);
  lv_obj_add_event_cb(btn, btn_event, LV_EVENT_CLICKED, (void *)id);
  btnObj[id] = btn;

  lv_obj_t *label = lv_label_create(parent);
  lv_label_set_text(label, txt);
  lv_obj_align_to(label, btn, LV_ALIGN_OUT_BOTTOM_MID, 0, 5);

  return btn;
}

void create_screen2() {
  GotoSetting = 0;
  screen2 = lv_obj_create(NULL);

  for (int i = 0; i < 4; i++)
    create_button(screen2, i + 4, 60 + i * 100, 120, btnNames[i + 4]);
  //create_button(screen2, i + 4, 60 + i * 100, 120, ("OUT " + String(i + 5)).c_str());

  lv_obj_t *back = lv_btn_create(screen2);
  lv_obj_align(back, LV_ALIGN_BOTTOM_MID, 0, -10);
  lv_obj_add_event_cb(
    back, [](lv_event_t *e) {
      lv_scr_load(screenMain);
      GotoSetting = 0;
    },
    LV_EVENT_CLICKED, NULL);
  lv_label_set_text(lv_label_create(back), "Back");
  for (int i = 4; i < 8; i++)
    setButtonState(i, outputState[i]);

  apply_theme_to(screen2);
}

void create_settings() {
  screenSettings = lv_obj_create(NULL);

  settingsSidebar = lv_obj_create(screenSettings);
  lv_obj_set_size(settingsSidebar, 130, 320);
  lv_obj_align(settingsSidebar, LV_ALIGN_LEFT_MID, 0, 0);

  settingsContent = lv_obj_create(screenSettings);
  lv_obj_set_size(settingsContent, 350, 320);
  lv_obj_align(settingsContent, LV_ALIGN_RIGHT_MID, 0, 0);
  create_settings_menu();
  show_display_settings();
  apply_theme_to(screenSettings);
}

void create_settings_menu() {
  const char *items[] = {
    "Display", "Clock", "Buttons", "WiFi", "System"
  };

  for (int i = 0; i < 5; i++) {
    lv_obj_t *btn = lv_btn_create(settingsSidebar);
    lv_obj_set_size(btn, 85, 40);
    lv_obj_set_pos(btn, 1, 5 + i * 50);

    lv_label_set_text(lv_label_create(btn), items[i]);

    lv_obj_add_event_cb(btn, settings_menu_event, LV_EVENT_CLICKED, (void *)i);
  }

  // Back
  lv_obj_t *back = lv_btn_create(settingsSidebar);
  lv_obj_set_size(back, 85, 40);
  lv_obj_align(back, LV_ALIGN_BOTTOM_MID, 0, 10);
  lv_label_set_text(lv_label_create(back), "Back");
  lv_obj_add_event_cb(
    back, [](lv_event_t *) {
      lv_scr_load(screenMain);
    },
    LV_EVENT_CLICKED, NULL);
}

void settings_menu_event(lv_event_t *e) {
  uint8_t id = (uint32_t)lv_event_get_user_data(e);
  lv_obj_clean(settingsContent);
  GotoSetting = 1;

  switch (id) {
    case 0: show_display_settings(); break;
    case 1: show_clock_settings(); break;
    case 2: show_button_settings(); break;
    case 3: lv_label_set_text(lv_label_create(settingsContent), "WiFi Settings"); break;
    case 4: systemSetting(); break;
  }
}

void systemSetting() {
  //lv_label_set_text(lv_label_create(settingsContent), "System Settings");
  lv_obj_t *title = lv_label_create(settingsContent);
  lv_label_set_text(title, "System Settings");
  lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 10);
  // ===== Slave Mode =====
  lv_obj_t *slaveSw = lv_switch_create(settingsContent);
  lv_obj_set_pos(slaveSw, 10, 50);

  if (slaveMode)
    lv_obj_add_state(slaveSw, LV_STATE_CHECKED);

  lv_obj_t *lblSlave = lv_label_create(settingsContent);
  lv_label_set_text(lblSlave, "Slave Mode");
  lv_obj_align_to(lblSlave, slaveSw, LV_ALIGN_OUT_RIGHT_MID, 10, 0);

  lv_obj_add_event_cb(
    slaveSw, [](lv_event_t *e) {
      bool state = lv_obj_has_state(
        lv_event_get_target(e),
        LV_STATE_CHECKED);

      saveSlaveMode(state);
    },
    LV_EVENT_VALUE_CHANGED, NULL);
  //////////////////////////////////////
  //**************************wifi Lan ********************
  lv_obj_t *LanSw = lv_switch_create(settingsContent);
  lv_obj_set_pos(LanSw, 10, 90);

  if (LanMode)
    lv_obj_add_state(LanSw, LV_STATE_CHECKED);

  lv_obj_t *lblLan = lv_label_create(settingsContent);
  lv_label_set_text(lblLan, "Lan Mode");
  lv_obj_align_to(lblLan, LanSw, LV_ALIGN_OUT_RIGHT_MID, 10, 0);

  lv_obj_add_event_cb(
    LanSw, [](lv_event_t *e) {
      bool state = lv_obj_has_state(
        lv_event_get_target(e),
        LV_STATE_CHECKED);

      saveLanMode(state);
    },
    LV_EVENT_VALUE_CHANGED, NULL);
}

bool darkMode = false;

void show_display_settings() {
  GotoSetting = 1;
  lv_obj_t *title = lv_label_create(settingsContent);
  lv_label_set_text(title, "Display Settings");
  lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 10);

  // Brightness
  lv_label_set_text(lv_label_create(settingsContent), "Brightness");
  lv_obj_align(lv_obj_get_child(settingsContent, 1), LV_ALIGN_TOP_LEFT, 10, 50);

  lv_obj_t *slider = lv_slider_create(settingsContent);
  lv_slider_set_range(slider, 10, 255);
  lv_slider_set_value(slider, brightness, LV_ANIM_OFF);
  lv_obj_set_pos(slider, 10, 80);

  lv_obj_add_event_cb(
    slider, [](lv_event_t *e) {
      brightness = lv_slider_get_value(lv_event_get_target(e));
      // setBrightness(brightness);
      ledcWrite(PWM_PIN, brightness);   // شدت نور
    },
    LV_EVENT_VALUE_CHANGED, NULL);

  // Dark Mode
  lv_obj_t *darkSw = lv_switch_create(settingsContent);
  lv_obj_set_pos(darkSw, 10, 130);
  if (darkMode) lv_obj_add_state(darkSw, LV_STATE_CHECKED);

  lv_label_set_text(lv_label_create(settingsContent), "Dark Mode");
  lv_obj_align_to(lv_obj_get_child(settingsContent, 4), darkSw, LV_ALIGN_OUT_RIGHT_MID, 10, 0);

  apply_theme();
  lv_scr_load(screenSettings);

  lv_obj_add_event_cb(
    darkSw, [](lv_event_t *e) {
      darkMode = lv_obj_has_state(lv_event_get_target(e), LV_STATE_CHECKED);
      apply_theme();
      create_main_screen();
      lv_scr_load(screenMain);
    },
    LV_EVENT_VALUE_CHANGED, NULL);
}

void apply_theme() {
  lv_color_t bg = darkMode ? lv_color_black() : lv_color_white();
  lv_color_t fg = darkMode ? lv_color_white() : lv_color_black();

  lv_obj_set_style_bg_color(lv_scr_act(), bg, 0);
  lv_obj_set_style_text_color(lv_scr_act(), fg, 0);
}

void show_clock_settings() {
  lv_label_set_text(lv_label_create(settingsContent), "Clock Settings");

  lv_obj_t *spinH = lv_spinbox_create(settingsContent);
  lv_spinbox_set_range(spinH, 0, 23);
  lv_spinbox_set_value(spinH, hour);
  lv_obj_set_pos(spinH, 10, 60);

  lv_obj_t *spinM = lv_spinbox_create(settingsContent);
  lv_spinbox_set_range(spinM, 0, 59);
  lv_spinbox_set_value(spinM, minute);
  lv_obj_set_pos(spinM, 120, 60);

  lv_obj_add_event_cb(
    spinH, [](lv_event_t *e) {
      hour = lv_spinbox_get_value(lv_event_get_target(e));
    },
    LV_EVENT_VALUE_CHANGED, NULL);

  lv_obj_add_event_cb(
    spinM, [](lv_event_t *e) {
      minute = lv_spinbox_get_value(lv_event_get_target(e));
    },
    LV_EVENT_VALUE_CHANGED, NULL);
}


void loadButtonNames() {
  prefs.begin("ُSetting", false);

  for (uint8_t i = 0; i < BTN_COUNT; i++) {
    String key = "b" + String(i);
    String name = prefs.getString(key.c_str(), "");

    if (name.length() == 0)
      snprintf(btnNames[i], sizeof(btnNames[i]), "OUT %d", i + 1);
    else
      name.toCharArray(btnNames[i], sizeof(btnNames[i]));
  }

  prefs.end();
}

void loadSlaveMode() {
  prefs.begin("ُSetting", false);
  slaveMode = prefs.getBool("slave", false);
  prefs.end();
  if (slaveMode) {
    Serial.println("slave mode on");
  } else {
    Serial.println("slave mode off");
  }
}

void loadLanMode() {
  prefs.begin("ُSetting", false);
  LanMode = prefs.getBool("Lan", false);
  prefs.end();
  if (LanMode) {
    Serial.println("Lan mode on");
  } else {
    Serial.println("Lan mode off");
  }
}

void saveSlaveMode(bool state) {
  prefs.begin("ُSetting", false);
  slaveMode = state;
  prefs.putBool("slave", slaveMode);
  Serial.print("Slave saved: ");
  Serial.println(slaveMode);
  prefs.end();
}

void saveLanMode(bool state) {
  prefs.begin("ُSetting", false);
  LanMode = state;
  prefs.putBool("Lan", LanMode);
  Serial.print("Slave saved: ");
  Serial.println(LanMode);
  prefs.end();
}

void saveButtonName(uint8_t id, const char *name) {
  prefs.begin("ُSetting", false);
  prefs.putString(("b" + String(id)).c_str(), name);
  prefs.end();
}

void show_button_settings() {
  lv_label_set_text(lv_label_create(settingsContent), "Button Names");

  for (int i = 0; i < BTN_COUNT; i++) {
    lv_obj_t *btn = lv_btn_create(settingsContent);
    lv_obj_set_size(btn, 140, 40);
    lv_obj_set_pos(btn, 10 + (i % 2) * 160, 50 + (i / 2) * 50);

    lv_label_set_text(lv_label_create(btn), btnNames[i]);

    lv_obj_add_event_cb(
      btn, [](lv_event_t *e) {
        uint8_t id = (uint32_t)lv_event_get_user_data(e);
        open_keyboard(id);
      },
      LV_EVENT_CLICKED, (void *)i);
  }
}

void open_keyboard(uint8_t id) {
  currentEditBtn = id;

  lv_obj_t *ta = lv_textarea_create(lv_scr_act());
  lv_obj_set_size(ta, 220, 40);
  lv_obj_align(ta, LV_ALIGN_TOP_MID, 0, 40);
  lv_textarea_set_text(ta, btnNames[id]);

  lv_obj_t *kb = lv_keyboard_create(lv_scr_act());
  lv_keyboard_set_textarea(kb, ta);

  lv_obj_add_event_cb(
    kb, [](lv_event_t *e) {
      if (lv_event_get_code(e) != LV_EVENT_READY) return;

      lv_obj_t *kb = lv_event_get_target(e);
      lv_obj_t *ta = lv_keyboard_get_textarea(kb);
      const char *txt = lv_textarea_get_text(ta);

      saveButtonName(currentEditBtn, txt);
      loadButtonNames();

      lv_obj_del(kb);
      lv_obj_del(ta);

      create_main_screen();
      lv_scr_load(screenMain);
    },
    LV_EVENT_READY, NULL);
}

void updateTempUI() {
  char buf[16];
  dtostrf(roomTemp, 4, 1, buf);
  lv_label_set_text_fmt(labelTemp, "%s °C", buf);
}

void create_main_screen() {
  GotoSetting = 0;
  screenMain = lv_obj_create(NULL);

  labelClock = lv_label_create(screenMain);
  lv_obj_set_style_text_font(labelClock, &lv_font_montserrat_18, 0);
  lv_obj_align(labelClock, LV_ALIGN_TOP_MID, 0, 10);

  labelTemp = lv_label_create(screenMain);
  lv_label_set_text(labelTemp, "--.- °C");
  lv_obj_set_style_text_font(labelTemp, &lv_font_montserrat_18, 0);
  lv_obj_align(labelTemp, LV_ALIGN_TOP_RIGHT, -10, 10);

  create_button(screenMain, 0, 60, 80, btnNames[0]);
  create_button(screenMain, 1, 60, 170, btnNames[1]);
  create_button(screenMain, 2, 310, 80, btnNames[2]);
  create_button(screenMain, 3, 310, 170, btnNames[3]);

  lv_obj_t *btnSet = lv_btn_create(screenMain);
  lv_obj_set_pos(btnSet, 10, 260);
  lv_obj_add_event_cb(
    btnSet, [](lv_event_t *e) {
      lv_scr_load(screenSettings);
    },
    LV_EVENT_CLICKED, NULL);
  lv_label_create(btnSet);
  lv_label_set_text(lv_obj_get_child(btnSet, 0), "Settings");



  lv_obj_t *btnNext = lv_btn_create(screenMain);
  lv_obj_set_pos(btnNext, 350, 260);
  lv_obj_add_event_cb(
    btnNext, [](lv_event_t *e) {
      apply_theme();
      lv_scr_load(screen2);
    },
    LV_EVENT_CLICKED, NULL);
  lv_label_create(btnNext);
  lv_label_set_text(lv_obj_get_child(btnNext, 0), "Next");
  apply_theme_to(screenMain);

  for (int i = 0; i < 4; i++) {
    setButtonState(i, outputState[i]);
    lv_obj_set_style_radius(btnObj[i], 18, 0);
    lv_obj_set_style_shadow_width(btnObj[i], 20, 0);
  }
}

void apply_theme_to(lv_obj_t *scr) {
  lv_color_t bg = darkMode ? lv_color_hex(0x121212) : lv_color_hex(0xF2F2F2);
  lv_color_t fg = darkMode ? lv_color_white() : lv_color_black();

  lv_obj_set_style_bg_color(scr, bg, 0);
  lv_obj_set_style_text_color(scr, fg, 0);
}