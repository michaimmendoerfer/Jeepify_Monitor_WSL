#include <Arduino.h>
#include "picoUI/actions.h"
#include "picoUI/screens.h"
#include "picoUI/images.h"
#include "picoUI/colors.h"
#include "fonts/fonts.h"
#include "main.h"
#include "picoButton.h"
#include "custom_functions.h"
#include <ArduinoJson.h>

uint8_t MultiPosToChange;
MultiMonitorClass *ActiveScreen;

String StartScreenOptions;
int StartScreenAktuellerStart = 0;
int StartScreenAktuellesEnde = 0;
lv_obj_t *LastScreen = NULL;

CompThing   *CompThingArray[4] = {NULL, NULL, NULL, NULL};
#pragma region Init

void ShowBackground(bool show)
{
	if (!show)
	{
		lv_obj_set_style_bg_img_src(objects.scr_start,        NULL, LV_PART_MAIN | LV_STATE_DEFAULT);
		lv_obj_set_style_bg_img_src(objects.scr_switch,       NULL, LV_PART_MAIN | LV_STATE_DEFAULT);
		lv_obj_set_style_bg_img_src(objects.scr_periphchoice, NULL, LV_PART_MAIN | LV_STATE_DEFAULT);
		lv_obj_set_style_bg_img_src(objects.scr_peer,         NULL, LV_PART_MAIN | LV_STATE_DEFAULT);
		lv_obj_set_style_bg_img_src(objects.scr_multi,        NULL, LV_PART_MAIN | LV_STATE_DEFAULT);
		lv_obj_set_style_bg_img_src(objects.scr_json,         NULL, LV_PART_MAIN | LV_STATE_DEFAULT);
		lv_obj_set_style_bg_img_src(objects.scr_volt,         NULL, LV_PART_MAIN | LV_STATE_DEFAULT);
		lv_obj_set_style_bg_img_src(objects.scr_eichen,       NULL, LV_PART_MAIN | LV_STATE_DEFAULT);
		lv_obj_set_style_bg_img_src(objects.scr_preferences,  NULL, LV_PART_MAIN | LV_STATE_DEFAULT);
		lv_obj_set_style_bg_img_src(objects.scr_settings,     NULL, LV_PART_MAIN | LV_STATE_DEFAULT);
	}
	else
	{
		lv_obj_set_style_bg_img_src(objects.scr_start,        &jeepifybackground_png, LV_PART_MAIN | LV_STATE_DEFAULT);
		lv_obj_set_style_bg_img_src(objects.scr_switch,       &jeepifybackground_png, LV_PART_MAIN | LV_STATE_DEFAULT);
		lv_obj_set_style_bg_img_src(objects.scr_periphchoice, &jeepifybackground_png, LV_PART_MAIN | LV_STATE_DEFAULT);
		lv_obj_set_style_bg_img_src(objects.scr_peer,         &jeepifybackground_png, LV_PART_MAIN | LV_STATE_DEFAULT);
		lv_obj_set_style_bg_img_src(objects.scr_multi,        &jeepifybackground_png, LV_PART_MAIN | LV_STATE_DEFAULT);
		lv_obj_set_style_bg_img_src(objects.scr_json,         &jeepifybackground_png, LV_PART_MAIN | LV_STATE_DEFAULT);
		lv_obj_set_style_bg_img_src(objects.scr_volt,         &jeepifybackground_png, LV_PART_MAIN | LV_STATE_DEFAULT);
		lv_obj_set_style_bg_img_src(objects.scr_eichen,       &jeepifybackground_png, LV_PART_MAIN | LV_STATE_DEFAULT);
		lv_obj_set_style_bg_img_src(objects.scr_preferences,  &jeepifybackground_png, LV_PART_MAIN | LV_STATE_DEFAULT);
		lv_obj_set_style_bg_img_src(objects.scr_settings,     &jeepifybackground_png, LV_PART_MAIN | LV_STATE_DEFAULT);

		lv_obj_set_style_bg_color(objects.scr_start,        lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
		lv_obj_set_style_bg_color(objects.scr_switch,       lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
		lv_obj_set_style_bg_color(objects.scr_periphchoice, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
		lv_obj_set_style_bg_color(objects.scr_peer,         lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
		lv_obj_set_style_bg_color(objects.scr_multi,        lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
		lv_obj_set_style_bg_color(objects.scr_json,         lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
		lv_obj_set_style_bg_color(objects.scr_volt,         lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
		lv_obj_set_style_bg_color(objects.scr_eichen,       lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
		lv_obj_set_style_bg_color(objects.scr_preferences,  lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
		lv_obj_set_style_bg_color(objects.scr_settings,     lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
	}
}
void FinalUpdate()
{
	//Rubicon Zoom
	float newSize = 400*SCREEN_RES_HOR/360;
	lv_img_set_zoom(objects.img_start_rubicon, 256*LV_HOR_RES/240);

	// Background
	if (!bitRead(Module.GetPreferences(), 2)) ShowBackground(false);
	else ShowBackground(true);	
	
	//Animationen
	if (!bitRead(Module.GetPreferences(), 3)) MY_ANIM = LV_SCR_LOAD_ANIM_NONE;
	
	//Navi
	lv_obj_set_style_text_font(Lbl_Navi_Volt,    					MY_FONT2, LV_PART_MAIN | LV_STATE_DEFAULT);

	//Start
	lv_obj_set_style_text_font(objects.lbl_start_version,    		MY_FONT2, LV_PART_MAIN | LV_STATE_DEFAULT);
		
	//Meter
	lv_obj_set_style_text_font(objects.lbl_meter_peername,    		MY_FONT3, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(objects.lbl_meter_periphname,  		MY_FONT3, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(objects.lbl_meter_value,       		MY_FONT3, LV_PART_MAIN | LV_STATE_DEFAULT);
	
	//Switch
	//lv_img_set_zoom(ui_ImgPeerChoice, 256*LV_HOR_RES/240);

	//PeriphChoice
	lv_obj_set_style_text_font(objects.lbl_periphchoice_scrname,    MY_FONT3, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(objects.lbl_periphchoice_periphname, MY_FONT3, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(objects.lbl_periphchoice_type,       MY_FONT2, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(objects.lbl_periphchoice_online,     MY_FONT2, LV_PART_MAIN | LV_STATE_DEFAULT);
	
	//Peer
	lv_obj_set_style_text_font(objects.lbl_peer_scrname,    		MY_FONT3, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(objects.cnt_peer,    				MY_FONT2, LV_PART_MAIN | LV_STATE_DEFAULT);
	
	//Multi
	lv_obj_set_style_text_font(objects.lbl_multi_scrname,           MY_FONT3, LV_PART_MAIN | LV_STATE_DEFAULT);
	
	//JSON
	lv_obj_set_style_text_font(objects.lbl_json_scrname,            MY_FONT3, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(objects.txt_json_1,				    MY_FONT1, LV_PART_MAIN | LV_STATE_DEFAULT);

	//Volt
	lv_obj_set_style_text_font(objects.lbl_volt_volt_value, 	    MY_FONT4, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(objects.lbl_volt_info1,		 	    MY_FONT2, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(objects.lbl_volt_info2, 	    		MY_FONT2, LV_PART_MAIN | LV_STATE_DEFAULT);
	//lv_obj_align(objects.lbl_volt_volt_value, LV_ALIGN_CENTER, 0, 0);
	//BtnVoltSave
	
	//Eichen
	lv_obj_set_style_text_font(objects.lbl_eichen_scrname, 	    	MY_FONT3, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(objects.lbl_eichen_1,		 	  	MY_FONT2, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(objects.btn_eichen_eichen_label,	  	MY_FONT2, LV_PART_MAIN | LV_STATE_DEFAULT);
	
	//Preferences	
	lv_obj_set_style_text_font(objects.lbl_pref_scrname, 			MY_FONT3, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(objects.lbl_pref_navi	, 			MY_FONT2, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(objects.lbl_pref_timearc, 			MY_FONT2, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(objects.lbl_pref_background,			MY_FONT2, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(objects.lbl_pref_animation, 			MY_FONT2, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(objects.lbl_pref_startscreen, 		MY_FONT2, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(objects.btn_pref_startscreen_label, 	MY_FONT2, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(objects.btn_pref_save_label,		 	MY_FONT2, LV_PART_MAIN | LV_STATE_DEFAULT);
	
	//Settings
	lv_obj_set_style_text_font(objects.lbl_set_scrname, 			MY_FONT3, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(objects.cnt_set, 			        MY_FONT2, LV_PART_MAIN | LV_STATE_DEFAULT);   
	
	//UnitChoice
	lv_obj_set_style_text_font(objects.lbl_unitchoice_peername, 			MY_FONT3, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(objects.lbl_unitchoice_periphname,	        MY_FONT2, LV_PART_MAIN | LV_STATE_DEFAULT);   
	
	
}
void picoUI_Init()
{
	create_screens();
	Scr_Navi_Init();
	FinalUpdate();
	ShowBackground(bitRead(Module.GetPreferences(), PREF_SHOW_BG));
}
#pragma endregion Init
#pragma region Scr_Navi
lv_obj_t *Scr_Navi;
lv_obj_t *Img_Navi_Wifi;
lv_obj_t *Lbl_Navi_Volt;
lv_obj_t *Arc_Navi_TimeArc;

lv_timer_t *Timer_Scr_Navi = NULL;
uint32_t TSLastClickNavi = -1;
void Scr_Navi_Init()
{
	lv_obj_t * Scr_Navi = lv_layer_top();

	Lbl_Navi_Volt = lv_label_create(Scr_Navi);
	lv_obj_set_pos(Lbl_Navi_Volt, LV_PCT(60), LV_PCT(85));
	lv_obj_set_size(Lbl_Navi_Volt, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
	lv_obj_set_style_text_opa(Lbl_Navi_Volt, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(Lbl_Navi_Volt, MY_FONT1, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_transform_zoom(Lbl_Navi_Volt, 256, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(Lbl_Navi_Volt, lv_color_hex(0xb26314), LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_label_set_text(Lbl_Navi_Volt, "4.27V");

	Arc_Navi_TimeArc = lv_arc_create(Scr_Navi);
	lv_obj_set_pos(Arc_Navi_TimeArc, LV_PCT(0), LV_PCT(0));
	lv_obj_set_size(Arc_Navi_TimeArc, LV_PCT(100), LV_PCT(100));
	lv_arc_set_bg_angles(Arc_Navi_TimeArc, 135, 45);
	lv_arc_set_range(Arc_Navi_TimeArc, 0, 100);
	lv_arc_set_value(Arc_Navi_TimeArc, 50);
	lv_obj_set_style_arc_rounded(Arc_Navi_TimeArc, true, LV_PART_INDICATOR | LV_STATE_DEFAULT);
	lv_obj_set_style_arc_color(Arc_Navi_TimeArc, lv_color_hex(common_2196f3), LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_arc_rounded(Arc_Navi_TimeArc, false, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_arc_color(Arc_Navi_TimeArc, lv_color_hex(common_2196f3), LV_PART_INDICATOR | LV_STATE_DEFAULT);
	lv_obj_set_style_arc_width(Arc_Navi_TimeArc, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_arc_width(Arc_Navi_TimeArc, 3, LV_PART_INDICATOR | LV_STATE_DEFAULT);
	lv_obj_set_style_transform_zoom(Arc_Navi_TimeArc, 256, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_clear_flag(Arc_Navi_TimeArc, LV_OBJ_FLAG_CLICKABLE);

	Img_Navi_Wifi = lv_img_create(Scr_Navi);
	lv_obj_set_pos(Img_Navi_Wifi, LV_PCT(46), LV_PCT(92));
	lv_obj_set_size(Img_Navi_Wifi, LV_PCT(8), LV_PCT(8));
	lv_obj_clear_flag(Img_Navi_Wifi, LV_OBJ_FLAG_SCROLLABLE);
	lv_obj_set_style_bg_opa(Img_Navi_Wifi, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(Img_Navi_Wifi, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_obj_set_style_pad_all(Img_Navi_Wifi, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
	lv_img_set_src(Img_Navi_Wifi, &icon_wlan);
	lv_img_set_size_mode(Img_Navi_Wifi, LV_IMG_SIZE_MODE_REAL);
	lv_img_set_zoom(Img_Navi_Wifi, 213);
	lv_img_set_antialias(Img_Navi_Wifi, true);
	lv_obj_set_size(Img_Navi_Wifi, 30, 25);

	static uint32_t user_data = 10;
		
	if (Timer_Scr_Navi) 
	{
		lv_timer_resume(Timer_Scr_Navi);
	}
	else 
	{
		Timer_Scr_Navi = lv_timer_create(Scr_Navi_Timer_update, 100,  &user_data);
	}

	lv_obj_add_flag(Scr_Navi, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(Scr_Navi, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_add_event_cb(Scr_Navi, Scr_Navi_event, LV_EVENT_ALL, NULL);
}
void Scr_Navi_event(lv_event_t *e)
{
	lv_event_code_t event_code = lv_event_get_code(e);
	lv_obj_t * target = lv_event_get_target(e); 
    if (event_code == LV_EVENT_SCREEN_UNLOADED)
	{
		DEBUG3("Navi unloaded\n\r");
		if (Timer_Scr_Navi) lv_timer_del(Timer_Scr_Navi);
		Timer_Scr_Navi = NULL;
	}
	if (event_code == LV_EVENT_PRESSED)
	{
		DEBUG3("Navi - pressed\n\r");
	
		TSLastClickNavi = millis();
	}
	if (event_code == LV_EVENT_GESTURE)
	{
		if (lv_indev_get_gesture_dir(lv_indev_get_act()) == LV_DIR_LEFT) 
		{
			lv_indev_wait_release(lv_indev_get_act());
			DEBUG3("Navi - Gesture - left\n\r");
			Knob.Clicked = true;
			Knob.Diff    = -1;
    	}
    	else if (lv_indev_get_gesture_dir(lv_indev_get_act()) == LV_DIR_RIGHT) 
		{
			lv_indev_wait_release(lv_indev_get_act());
			DEBUG3("Navi - Gesture - right\n\r");
			Knob.Clicked = true;
			Knob.Diff    = 1;
			
		}
		else if (lv_indev_get_gesture_dir(lv_indev_get_act()) == LV_DIR_TOP) 
		{
			lv_indev_wait_release(lv_indev_get_act());
			DEBUG3("Navi - Gesture - up\n\r");
			GestureUpRecognized = true;
		}
		else if (lv_indev_get_gesture_dir(lv_indev_get_act()) == LV_DIR_BOTTOM) 
		{
			lv_indev_wait_release(lv_indev_get_act());
			DEBUG3("Navi - Gesture - down\n\r");
		}
		else
		{
			DEBUG3("Navi - Gesture - not recognized ! Gesture was %d...\n\r", lv_indev_get_gesture_dir(lv_indev_get_act()));
		}
	}
	else if(event_code == LV_EVENT_LONG_PRESSED) 
	{
        lv_point_t p;
		lv_indev_get_point(lv_indev_get_act(), &p);
        
        // Passendes Widget auf dem aktiven Screen unter dem Finger suchen
        target = lv_indev_search_obj(lv_scr_act(), &p); 
        if (target != NULL)
		{
            DEBUG3("Navi - longpressed-event weitergegeben\n\r");
			DEBUG3("an %u\n\r", target);
			lv_event_send(target, LV_EVENT_LONG_PRESSED, NULL); 
        }
    }
	else if(event_code == LV_EVENT_CLICKED) 
	{
        lv_point_t p;
		lv_indev_get_point(lv_indev_get_act(), &p);
        
        // Passendes Widget auf dem aktiven Screen unter dem Finger suchen
        target = lv_indev_search_obj(lv_scr_act(), &p); 
        if (target != NULL)
		{
            DEBUG3("Navi - clicked-event weitergegeben\n\r");
			lv_event_send(target, LV_EVENT_CLICKED, NULL); 
        }
    }
}
void Scr_Navi_SendIcon(int color)
{
	switch (color)
	{
		case 0: //off
				lv_obj_set_style_img_recolor(Img_Navi_Wifi, lv_color_hex(0x555555), LV_PART_MAIN | LV_STATE_DEFAULT); break;
		case 1: //red
				lv_obj_set_style_img_recolor(Img_Navi_Wifi, lv_color_hex(0x990000), LV_PART_MAIN | LV_STATE_DEFAULT); break;
		case 2: //green
				lv_obj_set_style_img_recolor(Img_Navi_Wifi, lv_color_hex(0x009900), LV_PART_MAIN | LV_STATE_DEFAULT); break;
		case 3: //blue
				lv_obj_set_style_img_recolor(Img_Navi_Wifi, lv_color_hex(0x000099), LV_PART_MAIN | LV_STATE_DEFAULT); break;
	}
}
void Scr_Navi_Timer_update(lv_timer_t * timer)
{
	uint32_t aktZeit = millis();
	int color = 0;

	if (aktZeit - TSMsgSnd < MSGLIGHT_INTERVAL) color = 1; 
	if (aktZeit - TSMsgRcv < MSGLIGHT_INTERVAL) color = 2;
	if (aktZeit - TSPair   < PAIR_INTERVAL)     color = 3;
	
	Scr_Navi_SendIcon(color);

	#ifdef BATTERY_PORT
		char buf[10];
		static int BattCount;
		static int BattRaw;

		BattRaw += analogRead(BATTERY_PORT);
		BattCount++;

		if (BattCount == 20)
		{
			float Batt = 3.3/4095 * BattRaw/BattCount * BATTERY_DEVIDER;
			dtostrf(Batt, 0, 2, buf);
			strcat(buf, "V");
			lv_label_set_text(objects.lbl_start_bat, buf);
			BattCount = 0;
			BattRaw   = 0;
		}
	#endif

	uint32_t TimeDiff; 
	PeerClass *Peer = NULL;
	if      (lv_scr_act() == objects.scr_meter)  		Peer = PeerOf(ActivePeriphSensor);
	else if (lv_scr_act() == objects.scr_switch) 		Peer = PeerOf(ActivePeriphSwitch);
	else if (lv_scr_act() == objects.scr_peer)  		Peer = ActivePeer;
	else if (lv_scr_act() == objects.scr_volt)  		Peer = ActivePeer;
	else if (lv_scr_act() == objects.scr_eichen)		Peer = ActivePeer;
		
	if (Peer) TimeDiff = millis() - Peer->GetTSLastSeen();
	else 	  TimeDiff = millis() - TSMsgRcv;

	lv_color_t ArcColor = lv_color_hex(0x00ff00); //grün lv_color_hex(0x7C7E26);
	if (TimeDiff < 2000) 
	{
		if (Peer) 
		{
			if (Peer->GetdBm() < -90)      ArcColor = lv_color_hex(0xff0000); // rot	
			else if (Peer->GetdBm() < -85) ArcColor = lv_color_hex(0xffff00); // gelb			
		}
	}
	lv_obj_set_style_arc_color(Arc_Navi_TimeArc, ArcColor, LV_PART_INDICATOR | LV_STATE_DEFAULT);
	lv_arc_set_value(Arc_Navi_TimeArc, TimeDiff / 100);
}
#pragma endregion Scr_Navi
#pragma region UnitChoice
lv_obj_t *ReturnScreen = NULL;

void Scr_UnitChoice_loaded(lv_event_t * e)
{
	ReturnScreen = LastScreen;
	LastScreen = lv_scr_act();

	if (!ActivePeriph) { DEBUG3("no ACtivePeriph !\n\r"); return;}
		
	char buf[50];
	strcpy (buf, PeerOf(ActivePeriph)->GetName());
	strcat (buf, " - ");
	strcat (buf, ActivePeriph->GetName());

	lv_label_set_text(objects.lbl_unitchoice_peername, buf);
	
	if (ActivePeriph->GetPrimary() == PRIM_WATT)
	{
		lv_label_set_text(objects.lbl_unitchoice_primary, "Primary function is: Sensor (Watt)");
	}
	else if (ActivePeriph->GetPrimary() == PRIM_AMP)
	{
		lv_label_set_text(objects.lbl_unitchoice_primary, "Primary function is: Sensor (Amp)");
	}
	else if (ActivePeriph->GetPrimary() == PRIM_VOLT)
	{
		lv_label_set_text(objects.lbl_unitchoice_primary, "Primary function is: Sensor (Volt)");
	}
	else if (ActivePeriph->GetPrimary() == PRIM_SWITCH)
	{
		lv_label_set_text(objects.lbl_unitchoice_primary, "Primary function is: Switch");
	}

	if (!ActivePeriph->IsWatt()) 
	{
		lv_obj_add_flag(objects.img_unitchoice_watt, LV_OBJ_FLAG_HIDDEN);
		lv_obj_add_flag(objects.lbl_unitchoice_watt,  LV_OBJ_FLAG_HIDDEN);
	}
	else
	{
		lv_obj_clear_flag(objects.img_unitchoice_watt, LV_OBJ_FLAG_HIDDEN);
		lv_obj_clear_flag(objects.lbl_unitchoice_watt,  LV_OBJ_FLAG_HIDDEN);
	}
	if (!ActivePeriph->IsAmp()) 
	{
		lv_obj_add_flag(objects.img_unitchoice_amp, LV_OBJ_FLAG_HIDDEN);
		lv_obj_add_flag(objects.lbl_unitchoice_amp, LV_OBJ_FLAG_HIDDEN);
	}
	else
	{
		lv_obj_clear_flag(objects.img_unitchoice_amp, LV_OBJ_FLAG_HIDDEN);
		lv_obj_clear_flag(objects.lbl_unitchoice_amp, LV_OBJ_FLAG_HIDDEN);
	}
	if (!ActivePeriph->IsVolt()) 
	{
		lv_obj_add_flag(objects.img_unitchoice_volt, LV_OBJ_FLAG_HIDDEN);
		lv_obj_add_flag(objects.lbl_unitchoice_volt, LV_OBJ_FLAG_HIDDEN);
	}
	else
	{
		lv_obj_clear_flag(objects.img_unitchoice_volt, LV_OBJ_FLAG_HIDDEN);
		lv_obj_clear_flag(objects.lbl_unitchoice_volt, LV_OBJ_FLAG_HIDDEN);	
	}
	if (!ActivePeriph->IsSwitch()) 
	{
		lv_obj_add_flag(objects.img_unitchoice_switch, LV_OBJ_FLAG_HIDDEN);
	}
	else
	{
		lv_obj_clear_flag(objects.img_unitchoice_switch, LV_OBJ_FLAG_HIDDEN);
	}
}
void Scr_UnitChoice_unloaded(lv_event_t * e)
{}
void Scr_UnitChoice_event(lv_event_t * e)
{
	lv_event_code_t event_code = lv_event_get_code(e);
	lv_obj_t * target = lv_event_get_target(e); 
	if (event_code == LV_EVENT_CLICKED)
	{
		if (target == objects.img_unitchoice_amp)    ActivePeriph->SetPrimary(PRIM_AMP);
		if (target == objects.img_unitchoice_volt)   ActivePeriph->SetPrimary(PRIM_VOLT);
		if (target == objects.img_unitchoice_watt)   ActivePeriph->SetPrimary(PRIM_WATT);
		if (target == objects.img_unitchoice_switch) ActivePeriph->SetPrimary(PRIM_SWITCH);

		if (LastScreen) 
		{
			lv_scr_load_anim(ReturnScreen, MY_ANIM, MY_ANIM_TIME, 0, false);
		}
		else
		{
			lv_scr_load_anim(objects.scr_start, MY_ANIM, MY_ANIM_TIME, 0, false);
		}
	}
}
#pragma endregion UnitChoice
#pragma region Scr_MultiGauge
lv_timer_t *Timer_Scr_MultiGauge = NULL;
void Scr_MultiGauge_loaded(lv_event_t * e)
{
	static uint32_t user_data = 10;
	if (Timer_Scr_MultiGauge) 
	{
		lv_timer_resume(Timer_Scr_MultiGauge);
	}
	else 
	{
		Timer_Scr_MultiGauge = lv_timer_create(Scr_MultiGauge_Timer_update, 100,  &user_data);
	}
	ActiveScreen = &MultiGaugeScreen;
}
void Scr_MultiGauge_unloaded(lv_event_t * e)
{
	if (Timer_Scr_MultiGauge) lv_timer_del(Timer_Scr_MultiGauge);
	Timer_Scr_MultiGauge = NULL;
}
void Btn_MultiGauge_Up_clicked(lv_event_t * e)
{
	lv_scr_load_anim(objects.scr_periphchoice, MY_ANIM, MY_ANIM_TIME, 0, false);
}
void Btn_MultiGauge_Volt_clicked(lv_event_t * e)
{
	if (PeriphList.size() > 0) 
	{
		MultiPosToChange = 3;
		ActiveScreen = &MultiGaugeScreen;
		lv_scr_load_anim(objects.scr_periphchoice, MY_ANIM, MY_ANIM_TIME, 0, false);
	}
}
void Btn_MultiGauge_Verbrauch_clicked(lv_event_t * e)
{
	if (PeriphList.size() > 0) 
	{
		MultiPosToChange = 2;
		ActiveScreen = &MultiGaugeScreen;
		lv_scr_load_anim(objects.scr_periphchoice, MY_ANIM, MY_ANIM_TIME, 0, false);
	}
}
void Btn_MultiGauge_Solar_clicked(lv_event_t * e)
{
	if (PeriphList.size() > 0) 
	{
		MultiPosToChange = 1;
		ActiveScreen = &MultiGaugeScreen;
		lv_scr_load_anim(objects.scr_periphchoice, MY_ANIM, MY_ANIM_TIME, 0, false);
	}
}
void Btn_MultiGauge_Load_clicked(lv_event_t * e)
{
	if (PeriphList.size() > 0) 
	{
		MultiPosToChange = 0;
		ActiveScreen = &MultiGaugeScreen;
		lv_scr_load_anim(objects.scr_periphchoice, MY_ANIM, MY_ANIM_TIME, 0, false);
	}
}
void Scr_MultiGauge_Timer_update(lv_timer_t * timer)
{
	char buf[20];
	float value[3] = {0, 0, 0};
    PeriphClass *_Periph[4] = {NULL, NULL, NULL, NULL};
	
	int AnzeigeArt = PRIM_AMP;

	if (_Periph[0] && _Periph[1] && _Periph[2])
		if (_Periph[0]->IsWatt() && _Periph[1]->IsWatt() && _Periph[2]->IsWatt()) AnzeigeArt = PRIM_WATT;

	if (_Periph[0])
	{
		if (AnzeigeArt == PRIM_WATT) //Load
		{
			value[0] = _Periph[0]->GetValue(V_VOLT) * _Periph[0]->GetValue(V_AMP);
		}
		else
		{
			value[0] = _Periph[0]->GetValue(V_AMP);
		}

		FormatValue(value[0], buf);
		if (AnzeigeArt == PRIM_WATT) strcat(buf, " W");
		else strcat(buf, " A");

		lv_label_set_text(objects.lbl_multigauge_arcload, buf);
		lv_arc_set_value(objects.arc_multigauge_load, value[0]);
	}
	else
	{
		lv_label_set_text(objects.lbl_multigauge_arcload, "---");
		lv_arc_set_value(objects.arc_multigauge_load, 0);
	}

	if (_Periph[1])
	{
		if (AnzeigeArt == PRIM_WATT) //Solar
		{
			value[1] = _Periph[1]->GetValue(V_VOLT) * _Periph[1]->GetValue(V_AMP);
		}
		else
		{
			value[1] = _Periph[1]->GetValue(V_AMP);
		}
		
		FormatValue(value[1], buf);
		if (AnzeigeArt == PRIM_WATT) strcat(buf, " W");
		else strcat(buf, " A");

		lv_label_set_text(objects.lbl_multigauge_arcsolar, buf);
		lv_arc_set_value(objects.arc_multigauge_solar, value[1]);
	}
	else
	{
		lv_label_set_text(objects.lbl_multigauge_arcsolar, "---");
		lv_arc_set_value(objects.arc_multigauge_solar, 0);
	}

	if (_Periph[2])
	{
		if (AnzeigeArt == PRIM_WATT) //Verbrauch
		{
			value[2] = _Periph[2]->GetValue(V_VOLT) * _Periph[2]->GetValue(V_AMP);
		}
		else
		{
			value[2] = _Periph[2]->GetValue(V_AMP);
		}
		
		FormatValue(value[2], buf);
		if (AnzeigeArt == PRIM_WATT) strcat(buf, " W");
		else strcat(buf, " A");

		lv_label_set_text(objects.lbl_multigauge_arcverbrauch, buf);
		lv_arc_set_value(objects.arc_multigauge_verbrauch, value[2]);
	}
	else
	{
		lv_label_set_text(objects.lbl_multigauge_arcverbrauch, "---");
		lv_arc_set_value(objects.arc_multigauge_verbrauch, 0);
	}

	if (_Periph[3])
	{
		if (_Periph[3]->IsVolt())
		{
			value[3] = _Periph[3]->GetValue(V_VOLT); //VMon
			FormatValue(value[3], buf);
			strcat(buf, " V\n\r");
		}
	}
	else
	{
		strcpy(buf, "---\n\r");
	}
	
	float GesamtBilanz = 0;
	if (_Periph[0]->GetType() & P_IS_OUTPUT) GesamtBilanz -= value[0]; 
	else 									 GesamtBilanz += value[0];

	if (_Periph[1]->GetType() & P_IS_OUTPUT) GesamtBilanz -= value[1];
	else 									 GesamtBilanz += value[1];

	if (_Periph[2]->GetType() & P_IS_OUTPUT) GesamtBilanz -= value[2];
	else 									 GesamtBilanz += value[2];

	char buf2[15];
	FormatValue(GesamtBilanz, buf2);

	if (AnzeigeArt == PRIM_WATT) strcat(buf, " W");
	else strcat(buf, " A");
	strcat(buf, buf2);
	lv_label_set_text(objects.lbl_multigauge_volt, buf);
}
#pragma endregion Scr_MultiGauge
#pragma region Scr_Pref
uint32_t Prefs = 0;
void Scr_Pref_SetButtons(uint32_t _Prefs)
{
	if (bitRead(_Prefs, PREF_SHOW_NAVI)) 
		 lv_obj_add_state(objects.switch_pref_navi, LV_STATE_CHECKED);
	else 
		lv_obj_clear_state(objects.switch_pref_navi, LV_STATE_CHECKED);

	if (bitRead(_Prefs, PREF_SHOW_ARC)) 
		lv_obj_add_state(objects.switch_pref_timearc, LV_STATE_CHECKED);
	else
		lv_obj_clear_state(objects.switch_pref_timearc, LV_STATE_CHECKED);

	if (bitRead(_Prefs, PREF_SHOW_BG)) 
		lv_obj_add_state(objects.switch_pref_background, LV_STATE_CHECKED);
	else
		lv_obj_clear_state(objects.switch_pref_background, LV_STATE_CHECKED);

	if (bitRead(_Prefs, PREF_SHOW_ANIM)) 
		lv_obj_add_state(objects.switch_pref_animation, LV_STATE_CHECKED);
	else
		lv_obj_clear_state(objects.switch_pref_animation, LV_STATE_CHECKED);
}
void Scr_Pref_loaded(lv_event_t * e)
{
	StartScreenOptions = "Menu\nJSON";
	for (int i=0; i<MULTI_SCREENS; i++) 
	{
		StartScreenOptions += "\nMulti: ";
		StartScreenOptions += Screen[i].GetName();
	}
	for (int i=0; i<PeriphList.size(); i++) 
	{
		PeriphClass *Periph = PeriphList.get(i);
		StartScreenOptions += "\n<";
		StartScreenOptions +=FindPeerById(Periph->GetPeerId())->GetName();
		StartScreenOptions += "> ";
		StartScreenOptions += Periph->GetName();
	}

    preferences.begin("JeepifyInit", true);
        String startScreen = preferences.getString("StartScreen", "Menu");
		Prefs = preferences.getUInt("Preferences", 0);
    preferences.end();

	Scr_Pref_SetButtons(Prefs);
	DEBUG3("Pref bei load = %d", Prefs);

	lv_obj_t* label = lv_obj_get_child(objects.btn_pref_startscreen, 0);
	lv_label_set_text(label, startScreen.c_str());
}
void Scr_Pref_unloaded(lv_event_t * e)
{
	Prefs = Module.GetPreferences();

	Scr_Pref_SetButtons(Prefs);
	ShowBackground(bitRead(Module.GetPreferences(), PREF_SHOW_BG));
	DEBUG3("Pref bei unload = %d, Pref & PREF_SHOW_BG = %d", Prefs, Module.GetPreferences() & PREF_SHOW_BG);
}
void Scr_Pref_event(lv_event_t *e)
{
	lv_event_code_t event_code = lv_event_get_code(e);
	lv_obj_t * target = lv_event_get_target(e); 
	
	if (target == objects.switch_pref_navi)
	{
		if  (lv_obj_has_state(target, LV_STATE_CHECKED)) lv_obj_clear_state(target,   LV_STATE_CHECKED);
		else lv_obj_add_state(target, LV_STATE_CHECKED);
	} 
	else if (target == objects.switch_pref_timearc)
	{
		if  (lv_obj_has_state(target, LV_STATE_CHECKED)) 
		{
			lv_obj_clear_state(target,   LV_STATE_CHECKED);
			lv_obj_add_flag(Arc_Navi_TimeArc, LV_OBJ_FLAG_HIDDEN);
		}
		else 
		{
			lv_obj_add_state(target, LV_STATE_CHECKED);
			lv_obj_clear_flag(Arc_Navi_TimeArc, LV_OBJ_FLAG_HIDDEN);
		} 
	}
	else if (target == objects.switch_pref_background)
	{
		if  (lv_obj_has_state(target, LV_STATE_CHECKED)) lv_obj_clear_state(target,   LV_STATE_CHECKED);
		else lv_obj_add_state(target, LV_STATE_CHECKED);

		ShowBackground(lv_obj_has_state(target,  LV_STATE_CHECKED));
	} 
	else if (target == objects.switch_pref_animation)
	{
		if  (lv_obj_has_state(target, LV_STATE_CHECKED)) lv_obj_clear_state(target,   LV_STATE_CHECKED);
		else lv_obj_add_state(target, LV_STATE_CHECKED);
	} 
}
void Btn_Pref_StartScreen_Next_clicked(lv_event_t *e)
{
	lv_obj_t* label = lv_obj_get_child(objects.btn_pref_startscreen, 0);
	String aktuellerWert = lv_label_get_text(label);
	
	// Aktuellen Text im Gesamt-String suchen
	int start = StartScreenOptions.indexOf(aktuellerWert);
	int naechsterStart = 0; // Standard: Falls nichts gefunden oder am Ende -> zurück zu "Menu" (Index 0)
	
	if (start != -1) 
	{
		// Zeilenumbruch hinter dem aktuellen Eintrag suchen
		int ende = StartScreenOptions.indexOf('\n', start);
		
		// Wenn noch ein Zeilenumbruch folgt, beginnt dahinter der nächste Eintrag
		if (ende != -1 && (ende + 1) < StartScreenOptions.length()) 
		{
			naechsterStart = ende + 1;
		}
	}
	
	// Ende des neuen Eintrags bestimmen
	int naechstesEnde = StartScreenOptions.indexOf('\n', naechsterStart);
	if (naechstesEnde == -1) 
	{
		naechstesEnde = StartScreenOptions.length();
	}
	
	String neuerWert = StartScreenOptions.substring(naechsterStart, naechstesEnde);
	lv_label_set_text(label, neuerWert.c_str());
}	
void Btn_Pref_Save_clicked(lv_event_t *e)
{
	char buf[50];
	lv_obj_t* label = lv_obj_get_child(objects.btn_pref_startscreen, 0);
	strcpy(buf, lv_label_get_text(label));

	Prefs = 0;
	MY_ANIM = LV_SCR_LOAD_ANIM_NONE;
	
	#define SWITCH_CHECKED(obj) lv_obj_has_state(objects.switch_pref_##obj, LV_STATE_CHECKED)
	if (SWITCH_CHECKED(animation)) 
	{
		DEBUG3("Animation checked\n\r");
		bitSet(Prefs, PREF_SHOW_ANIM);
		MY_ANIM = LV_SCR_LOAD_ANIM_FADE_ON;
	}	
	if (SWITCH_CHECKED(background)) 
	{
		DEBUG3("Background checked\n\r");
		bitSet(Prefs, PREF_SHOW_BG);
	}
	if (SWITCH_CHECKED(navi)) 
	{
		DEBUG3("Navi checked\n\r");
		bitSet(Prefs, PREF_SHOW_NAVI);
	}
	if (SWITCH_CHECKED(timearc)) 
	{
		DEBUG3("Timearc checked\n\r");
		bitSet(Prefs, PREF_SHOW_ARC);
	}
	#undef SWITCH_CHECKED
	
	Module.SetPreferences(Prefs);
	DEBUG3("Pref bei save nach buttoncheck = %d", Prefs);
	DEBUG3("Module.GetPreferences() bei save nach buttoncheck = %d", Module.GetPreferences());

	preferences.begin("JeepifyInit", false);
	if (preferences.getString("StartScreen", "") != buf)
	{
		preferences.putString("StartScreen", buf);
		DEBUG3("StartScreen set to %s\n\r", buf);
	}
	
	if (preferences.getUInt("Preferences", 0) != Module.GetPreferences())
	{
		preferences.putUInt("Preferences", Module.GetPreferences());
		DEBUG3("Preferences set to %d\n\r", Module.GetPreferences());
	}
	preferences.end();

	ShowMessageBox("Saving...", "Done!", 1500, 200);
	lv_scr_load_anim(objects.scr_start, MY_ANIM, MY_ANIM_TIME, 1000, false);
	}
#pragma endregion Scr_Prev
#pragma region Scr_PeriphChoice
lv_timer_t *Timer_Scr_PeriphChoice = NULL;
void Scr_PeriphChoice_loaded(lv_event_t * e)
{
    static uint32_t user_data = 10;
	LastScreen = lv_scr_act();
	
	if (!ActivePeriph) ActivePeriph = FindNextPeriph(NULL, NULL, SENS_TYPE_ALL, CIRCULAR);
	if (!ActivePeriph) return;

	DEBUG3("PeriphChoice loaded - ActivePeriph = %s\n\r", ActivePeriph->GetName());
	ActivePeriph->SetPrimHelper(ActivePeriph->GetPrimary());

	Scr_PeriphChoice_FillScreen(e);

	if (Timer_Scr_PeriphChoice) 
	{
		lv_timer_resume(Timer_Scr_PeriphChoice);
	}
	else 
	{
		Timer_Scr_PeriphChoice = lv_timer_create(Scr_PeriphChoice_Timer_update, 100,  &user_data);
	}
}
void Scr_PeriphChoice_unloaded(lv_event_t * e)
{
    if (Timer_Scr_PeriphChoice) lv_timer_del(Timer_Scr_PeriphChoice);
	Timer_Scr_PeriphChoice = NULL;
}
void Scr_PeriphChoice_Return(lv_event_t * e)
{
	if (ActiveScreen == &MultiGaugeScreen)
		lv_scr_load_anim(objects.scr_multigauge, MY_ANIM, MY_ANIM_TIME, 0, false);
	else
		lv_scr_load_anim(objects.scr_multi, MY_ANIM, MY_ANIM_TIME, 0, false);
}
void Scr_PeriphChoice_FillScreen(lv_event_t * e)
{
	PeerClass *P;
	if (!ActivePeriph) ActivePeriph = FindNextPeriph(NULL, NULL, SENS_TYPE_ALL, CIRCULAR);
	
	if (!ActivePeriph) return;
	
	P = PeerOf(ActivePeriph);
	DEBUG3("PeriphChoice fillscreen - ActivePeriph = %s\n\r", ActivePeriph->GetName());
	
	switch (ActivePeriph->GetPrimHelper()) 
	{
		case PRIM_SWITCH: lv_label_set_text_fmt(objects.lbl_periphchoice_periphname, "%s: (SW)", ActivePeriph->GetName()); break;
		case PRIM_VOLT:   lv_label_set_text_fmt(objects.lbl_periphchoice_periphname, "%s: (V)",  ActivePeriph->GetName()); break;
		case PRIM_AMP:    lv_label_set_text_fmt(objects.lbl_periphchoice_periphname, "%s: (A)",  ActivePeriph->GetName()); break;
		case PRIM_WATT:   lv_label_set_text_fmt(objects.lbl_periphchoice_periphname, "%s: (W)",  ActivePeriph->GetName()); break;
		default:          lv_label_set_text_fmt(objects.lbl_periphchoice_periphname, "%s: (?)",  ActivePeriph->GetName()); break;
	}
	
	if (P)
	{
		lv_label_set_text(objects.lbl_periphchoice_scrname, P->GetName());

		if (millis()- P->GetTSLastSeen() > OFFLINE_INTERVAL) 
			lv_label_set_text(objects.lbl_periphchoice_online, "Offline");
		else 
			lv_label_set_text(objects.lbl_periphchoice_online, "Online");
	}
	else
	{
		lv_label_set_text(objects.lbl_periphchoice_scrname, "Unknown");
		lv_label_set_text(objects.lbl_periphchoice_online, "Offline");
	}

	lv_label_set_text(objects.lbl_periphchoice_type, TypeInText(ActivePeriph->GetType())); 

	lv_obj_t *img = lv_obj_get_child(objects.img_periphchoice, 0);
	if (img)
	{
		if (ActivePeriph->GetPrimHelper() == PRIM_SWITCH) lv_img_set_src(img, &kipp_1_on_120); 
		else lv_img_set_src(img, &menubtn1_png);
	}

	DEBUG3("PeriphChoice fillscreen ende\n\r");
	
}
void Btn_PeriphChoice_Next_clicked(lv_event_t * e)
{
	if (!ActivePeriph) return;
	
	int OldPrim = ActivePeriph->GetPrimHelper();
	int NewPrim = OldPrim;

	static int StartPrim = 0;
	if (StartPrim == 0) StartPrim = OldPrim;

	if      ((OldPrim == PRIM_SWITCH) && (ActivePeriph->GetType() & P_IS_VOLT)) NewPrim = PRIM_VOLT;
	else if ((OldPrim == PRIM_SWITCH) && (ActivePeriph->GetType() & P_IS_AMP))  NewPrim = PRIM_AMP;
	else if ((OldPrim == PRIM_VOLT) && (ActivePeriph->GetType() & P_IS_AMP))    NewPrim = PRIM_AMP;
	else if ((OldPrim == PRIM_VOLT) && (ActivePeriph->GetType() & P_IS_SWITCH)) NewPrim = PRIM_SWITCH;
	else if ((OldPrim == PRIM_AMP) && (ActivePeriph->GetType() & P_IS_VOLT))    NewPrim = PRIM_WATT;
	else if ((OldPrim == PRIM_AMP) && (ActivePeriph->GetType() & P_IS_SWITCH))  NewPrim = PRIM_SWITCH;
	else if ((OldPrim == PRIM_WATT) && (ActivePeriph->GetType() & P_IS_SWITCH)) NewPrim = PRIM_SWITCH;
	else if ( OldPrim == PRIM_WATT)   											NewPrim = PRIM_VOLT;

	DEBUG3("STartPrim = %d, OldPrim=%d, NewPrim=%d, getType: %d, ActivePeriph->GetPrimary()=%d\n\r", StartPrim, OldPrim, NewPrim, ActivePeriph->GetType(), ActivePeriph->GetPrimary());

	if (NewPrim != StartPrim)
	{
		ActivePeriph->SetPrimHelper(NewPrim);
		DEBUG3("ActivePeriph->SetPrimHelper(NewPrim)=%d\n\r", NewPrim);
	}
	else
	{
		PeriphClass *PeriphT = FindNextPeriph(NULL, ActivePeriph, SENS_TYPE_ALL, CIRCULAR);
		if (PeriphT) 
		{
			ActivePeriph = PeriphT;
			ActivePeriph->SetPrimHelper(ActivePeriph->GetPrimary());
			StartPrim = 0;
			DEBUG3("new: StartPrim: %d, ActivePeriph: %s, ActivePeriph->GetPrimary()=%d\n\r", StartPrim, ActivePeriph->GetName(), ActivePeriph->GetPrimary());
		}
	}
	Scr_PeriphChoice_FillScreen(e);

}
void Btn_PeriphChoice_Prev_clicked(lv_event_t * e)
{
	if (!ActivePeriph) return;
	
	int OldPrim = ActivePeriph->GetPrimHelper();
	int NewPrim = OldPrim;

	static int StartPrim = 0;
	if (StartPrim == 0) StartPrim = OldPrim;

	if      ( OldPrim == PRIM_WATT) NewPrim = PRIM_AMP;
  	else if ((OldPrim == PRIM_AMP) && (ActivePeriph->GetType() & P_IS_VOLT))    NewPrim = PRIM_VOLT;
	else if ((OldPrim == PRIM_AMP) && (ActivePeriph->GetType() & P_IS_SWITCH))  NewPrim = PRIM_SWITCH;								
	else if ((OldPrim == PRIM_VOLT) && (ActivePeriph->GetType() & P_IS_SWITCH)) NewPrim = PRIM_SWITCH;
	else if ((OldPrim == PRIM_VOLT) && (ActivePeriph->GetType() & P_IS_AMP))    NewPrim = PRIM_WATT;
	else if ((OldPrim == PRIM_SWITCH) && (ActivePeriph->GetType() & P_IS_VOLT) && (ActivePeriph->GetType() & P_IS_AMP)) NewPrim = PRIM_WATT;
	else if ((OldPrim == PRIM_SWITCH) && (ActivePeriph->GetType() & P_IS_AMP)) NewPrim = PRIM_AMP;
	else if ((OldPrim == PRIM_SWITCH) && (ActivePeriph->GetType() & P_IS_VOLT)) NewPrim = PRIM_VOLT;
	
	DEBUG3("StartPrim = %d, OldPrim=%d, NewPrim=%d, ActivePeriph->GetPrimary()=%d\n\r", StartPrim, OldPrim, NewPrim, ActivePeriph->GetPrimary());

	if (NewPrim != StartPrim)
	{
		ActivePeriph->SetPrimHelper(NewPrim);
		DEBUG3("ActivePeriph->SetPrimHelper(NewPrim)=%d\n\r", NewPrim);
	}
	else
	{
		PeriphClass *PeriphT = FindPrevPeriph(NULL, ActivePeriph, SENS_TYPE_ALL, CIRCULAR);
		if (PeriphT) 
		{
			ActivePeriph = PeriphT;
			ActivePeriph->SetPrimHelper(ActivePeriph->GetPrimary());
			StartPrim = 0;
			DEBUG3("new: StartPrim: %d,  ActivePeriph: %s, ActivePeriph->GetPrimary()=%d\n\r", StartPrim, ActivePeriph->GetName(), ActivePeriph->GetPrimary());

		}
	}
	Scr_PeriphChoice_FillScreen(e);
}
void Btn_PeriphChoice_Up_clicked(lv_event_t * e)
{
	Scr_PeriphChoice_Return(e);
}
void Btn_PeriphChoice_clicked(lv_event_t * e)
{		
	if (ActiveScreen == &MultiGaugeScreen)
	{
		//vielleicht Primary in Activescreen festlegen
		ActiveScreen->AddPeriph(MultiPosToChange, ActivePeriph);
		ActiveScreen->SetPrimToShow(MultiPosToChange, ActivePeriph->GetPrimHelper());
	}
	else
	{
		Screen[ActiveMultiScreen].AddPeriph(MultiPosToChange, ActivePeriph);
		Screen[ActiveMultiScreen].SetPrimToShow(MultiPosToChange, ActivePeriph->GetPrimHelper());
	}	
	
	Scr_PeriphChoice_Return(e);
}
void Scr_PeriphChoice_Timer_update(lv_timer_t * timer)
{
	DEBUG3("PeriphChoice Timer update (%u)\n\r", millis());
	
}
#pragma endregion Scr_PeriphChoice
#pragma region Scr_Start
void Scr_Start_loaded(lv_event_t * e)
{
}
void Scr_Start_unloaded(lv_event_t * e)
{
}
void Btn_Start_1_clicked(lv_event_t * e)
{
	if (!ActivePeriphSensor) ActivePeriphSensor = FindNextPeriph(NULL, NULL, P_IS_PRIMARY_SENSOR, CIRCULAR, FUCKLINE);
	if (ActivePeriphSensor) 
	{	
		DEBUG3("PeriphName = %s\n\r", ActivePeriphSensor->GetName());
		//ActivePeriphShown = ActivePeriphSensor;
		lv_scr_load_anim(objects.scr_meter, MY_ANIM, MY_ANIM_TIME, 0, false);
	}
}
void Btn_Start_2_clicked(lv_event_t * e)
{
	if (!ActivePeriphSwitch) ActivePeriphSwitch = FindNextPeriph(NULL, NULL, P_IS_PRIMARY_SWITCH, CIRCULAR, FUCKLINE);
	if (ActivePeriphSwitch) 
	{
		//ActivePeriphShown = ActivePeriphSwitch;
		Serial.printf("Menu - 2 - ActivePeriphSwitch is %s\n\r", ActivePeriphSwitch->GetName());
		lv_scr_load_anim(objects.scr_meter, MY_ANIM, MY_ANIM_TIME, 0, false);
	}
}
void Btn_Start_Up_clicked(lv_event_t *e)
{
	lv_scr_load_anim(objects.scr_preferences, MY_ANIM, MY_ANIM_TIME, 0, false);
}	
#pragma endregion Scr_Start
#pragma region Scr_Meter
lv_timer_t *Timer_Scr_Meter = NULL;
void Scr_Meter_loaded(lv_event_t * e)
{
	LastScreen = lv_scr_act();
	if (ActivePeriphSensor)
	{
		DEBUG3("ActivePeriphSensor = %u\n\r", ActivePeriphSensor);
		uint16_t newSize = 256*SCREEN_RES_HOR/360; //+5
    
		if (ActivePeriphSensor->GetPrimary() == PRIM_VOLT)      lv_img_set_src(objects.img_meter_top, &meter_scale_v);
		else if (ActivePeriphSensor->GetPrimary() == PRIM_AMP)  lv_img_set_src(objects.img_meter_top, &meter_scale_a);
		else if (ActivePeriphSensor->GetPrimary() == PRIM_WATT) lv_img_set_src(objects.img_meter_top, &meter_scale_w);

		lv_img_set_zoom(objects.img_meter_top, newSize);
		lv_obj_set_width(objects.img_meter_top, LV_SIZE_CONTENT);   /// 1
		lv_obj_set_height(objects.img_meter_top, LV_SIZE_CONTENT);    /// 1
		
		lv_obj_clear_flag(objects.img_meter_top, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_SCROLL_ELASTIC | LV_OBJ_FLAG_SCROLL_MOMENTUM | LV_OBJ_FLAG_SCROLL_CHAIN);     /// Flags
		lv_obj_move_background(objects.img_meter_top);
			
		lv_obj_invalidate(objects.img_meter_top);    // Erzwingt das Neuzeichnen
		
		lv_img_set_zoom(objects.img_meter_zeiger, newSize);
		lv_obj_set_width(objects.img_meter_zeiger, LV_SIZE_CONTENT);   /// 1
		lv_obj_set_height(objects.img_meter_zeiger, LV_SIZE_CONTENT);    /// 1
		
		lv_img_set_pivot(objects.img_meter_zeiger, 5, 150); 
		
		lv_obj_add_flag(objects.img_meter_zeiger, LV_OBJ_FLAG_ADV_HITTEST);     /// Flags
		lv_obj_clear_flag(objects.img_meter_zeiger, LV_OBJ_FLAG_SCROLLABLE);      /// Flags
		
		switch (SCREEN_RES_VER)
		{
			case 240:
				lv_obj_set_y(objects.img_meter_zeiger, lv_pct(-17)); 
				break;
			case 360:
				lv_obj_set_y(objects.img_meter_zeiger, lv_pct(30));    
				break;
			case 466:
				lv_obj_set_y(objects.img_meter_zeiger, lv_pct(2));    
				break;
			default:
				lv_obj_set_y(objects.img_meter_zeiger, lv_pct(-4));    
				break;
		}   

		static uint32_t user_data = 10;
		
		if (Timer_Scr_Meter) 
		{
			lv_timer_resume(Timer_Scr_Meter);
		}
		else 
		{
			Timer_Scr_Meter = lv_timer_create(Scr_Meter_Timer_update, 100,  &user_data);
		}
	}
}
void Scr_Meter_Timer_update(lv_timer_t * timer)
{	
	PeerClass *peer = PeerOf(ActivePeriphSensor);
	if (peer->GetName()) lv_label_set_text_fmt(objects.lbl_meter_peername, "%.6s (%d dBm)", peer->GetName(), peer->GetdBm());
	if (ActivePeriphSensor->GetName()) lv_label_set_text_fmt(objects.lbl_meter_periphname, "%.6s", ActivePeriphSensor->GetName());
    
	char buf[10];
	float value = 0;
    int Range = 485;	
    int Angle = 0;
    int Tick = 0;
    
    switch (ActivePeriphSensor->GetPrimary())
    {
        case PRIM_AMP:  value = ActivePeriphSensor->GetValue(V_AMP); 
                        Angle = -Range + (int)((value * 2.0f * 30) / 15.0f); //KI
                        break;
        case PRIM_VOLT: value = ActivePeriphSensor->GetValue(V_VOLT); 
                        Tick = 2*Range/15;
                        Angle = -Range+value*Tick;
                        break;
        case PRIM_WATT: value = ActivePeriphSensor->GetValue(V_VOLT) * ActivePeriphSensor->GetValue(V_AMP); 
                        Tick = 2*Range/400;
                        Angle = -Range+value*Tick;
                        break;
    }
	static int TestV;
	TestV++;
	if (TestV > 300) TestV=0;

    lv_img_set_angle(objects.img_meter_zeiger, Angle);
    
	if (abs(value) < SCHWELLE) value = 0;

	FormatValue(value, buf);
	
	if (ActivePeriphSensor->GetPrimary() == PRIM_AMP)       strcat(buf, " A");
	else if (ActivePeriphSensor->GetPrimary() == PRIM_VOLT) strcat(buf, " V");
	else if (ActivePeriphSensor->GetPrimary() == PRIM_WATT) strcat(buf, " W");
	
	lv_label_set_text(objects.lbl_meter_value, buf);
}
void Scr_Meter_unloaded(lv_event_t * e)
{
	if (Timer_Scr_Meter) lv_timer_del(Timer_Scr_Meter);
	Timer_Scr_Meter = NULL;
}
void Btn_Meter_Prev_clicked(lv_event_t * e)
{
	DEBUG3("Prev Periph will be: %s\n\r", ActivePeriphSensor->GetName());
	ActivePeriphSensor = FindPrevPeriph(NULL, ActivePeriphSensor, P_IS_PRIMARY_SENSOR, CIRCULAR);
	lv_scr_load_anim(objects.scr_meter, MY_ANIM, MY_ANIM_TIME, 0, false);
}
void Btn_Meter_Next_clicked(lv_event_t * e)
{	
	DEBUG3("Next Periph will be: %s\n\r", ActivePeriphSensor->GetName());
	ActivePeriphSensor = FindNextPeriph(NULL, ActivePeriphSensor, P_IS_PRIMARY_SENSOR, CIRCULAR);
	lv_scr_load_anim(objects.scr_meter, MY_ANIM, MY_ANIM_TIME, 0, false);
}
void Btn_Meter_Up_clicked(lv_event_t * e)
{
	lv_scr_load_anim(objects.scr_start, MY_ANIM, MY_ANIM_TIME, 0, false);
}
void Scr_Meter_event(lv_event_t * e)
{
	lv_event_code_t event_code = lv_event_get_code(e);
	lv_obj_t * target = lv_event_get_target(e); 
    
DEBUG3("Scr_Meter - target = %u\n\r", target);
DEBUG3("img_top = %u\n\r", objects.img_meter_top);

	if (event_code == LV_EVENT_GESTURE)
	{
		if (lv_indev_get_gesture_dir(lv_indev_get_act()) == LV_DIR_LEFT) 
		{
			lv_indev_wait_release(lv_indev_get_act());
			DEBUG3("Meter - Gesture - left\n\r");
			Btn_Meter_Next_clicked(e);
			
    	}
    	else if (lv_indev_get_gesture_dir(lv_indev_get_act()) == LV_DIR_RIGHT) 
		{
			lv_indev_wait_release(lv_indev_get_act());
			DEBUG3("Meter - Gesture - right\n\r");
			Btn_Meter_Prev_clicked(e);
			
		}
		else if (lv_indev_get_gesture_dir(lv_indev_get_act()) == LV_DIR_TOP) 
		{
			lv_indev_wait_release(lv_indev_get_act());
			DEBUG3("Meter - Gesture - up\n\r");
			Btn_Meter_Up_clicked(e);
		}
		else
		{
			DEBUG3("Meter - Gesture - not recognized ! Gesture was %d...\n\r", lv_indev_get_gesture_dir(lv_indev_get_act()));
		}
	}
	else if (event_code == LV_EVENT_LONG_PRESSED)
	{
		DEBUG3("Scr_Meter longpressed drin\n\r");
		ActivePeriph = ActivePeriphSensor;
		DEBUG3("ActivePeriph = %u\n\r", ActivePeriph);
		
		lv_scr_load_anim(objects.scr_unitchoice, MY_ANIM, MY_ANIM_TIME, 0, false);
	}
	else if (event_code == LV_EVENT_CLICKED)
	{
		
	}
}
#pragma endregion Scr_Meter
#pragma region Scr_Switch
lv_timer_t *Timer_Scr_Switch = NULL;
uint32_t TSLastClickSwitch = -1;

void Scr_Switch_loaded(lv_event_t * e)
{
	CompThingArray[0] = new CompButton;
	CompThingArray[0]->Setup(lv_scr_act(), 0, 0, 0, 2, ActivePeriphSwitch, Scr_Switch_clicked);
	CompThingArray[0]->Update();
	
	static uint32_t user_data = 10;
	
	if (Timer_Scr_Switch) 
	{
		lv_timer_resume(Timer_Scr_Switch);
	}
	else 
	{
		Timer_Scr_Switch = lv_timer_create(Scr_Switch_Timer_update, 100,  &user_data);
	}
}
void Scr_Switch_Timer_update(lv_timer_t * timer)
{
	if (CompThingArray[0]) CompThingArray[0]->Update();
}
void Scr_Switch_unloaded(lv_event_t * e)
{
	if (CompThingArray[0]) 
	{
		delete CompThingArray[0];
		CompThingArray[0] = NULL;
	}
}
void Btn_Switch_Prev_clicked(lv_event_t * e)
{
	ActivePeriphSwitch = FindPrevPeriph(NULL, ActivePeriphSwitch, P_IS_PRIMARY_SWITCH, CIRCULAR);
	if (ActivePeriphSwitch) lv_scr_load_anim(objects.scr_switch, MY_ANIM, MY_ANIM_TIME, 0, false);
	//Update??
}
void Btn_Switch_Next_clicked(lv_event_t * e)
{	
	ActivePeriphSwitch = FindNextPeriph(NULL, ActivePeriphSwitch, P_IS_PRIMARY_SWITCH, CIRCULAR);
	if (ActivePeriphSwitch) lv_scr_load_anim(objects.scr_switch, MY_ANIM, MY_ANIM_TIME, 0, false);
	//Update??
}
void Btn_Switch_Up_clicked(lv_event_t * e)
{
	lv_scr_load_anim(objects.scr_start, MY_ANIM, MY_ANIM_TIME, 0, false);
}
void Scr_Switch_clicked(lv_event_t * e)
{
	lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t * target = lv_event_get_target(e);
	
	if (event_code == LV_EVENT_CLICKED) 
	{
		ActivePeriphSwitch->SetChanged(true);
			
			if (lv_obj_get_state(target) == LV_IMGBTN_STATE_DISABLED) 		  ActivePeriphSwitch->SetValue(0.0);
			if (lv_obj_get_state(target) == LV_IMGBTN_STATE_CHECKED_RELEASED) ActivePeriphSwitch->SetValue(1.0);
			
			ToggleSwitch(ActivePeriphSwitch);
	}	
}
#pragma endregion Scr_Switch
#pragma region Scr_JSON
void Scr_JSON_loaded(lv_event_t * e)
{
    if (jsondataBuf[0] != '\0') 
    { 
        JsonDocument doc;
        
        DeserializationError error = deserializeJson(doc, jsondataBuf);
        if (!error) {
            if (doc["Node"] != NODE_NAME) { 
                //lv_textarea_set_placeholder_text(ui_TxtJSON1, jsondataBuf);
                lv_textarea_set_placeholder_text(objects.txt_json_1, jsondataBuf);
            }
        }
        jsondataBuf[0] = '\0'; 
    }
}
void Scr_JSON_unloaded(lv_event_t * e)
{
}   
#pragma endregion Scr_JSON
#pragma region Scr_Peer
lv_timer_t *Timer_Scr_Peer = NULL;
uint32_t TSLastClickPeer = -1;

void Scr_Peer_loaded(lv_event_t * e)
{
    if (!ActivePeer) ActivePeer = FindNextPeer(NULL, MODULE_ALL, CIRCULAR);
	
	lv_label_set_recolor(objects.lbl_peer_scrname, true);
	lv_label_set_text(objects.lbl_peer_scrname, ActivePeer->GetName());

	static uint32_t user_data = 10;
	
	if (Timer_Scr_Peer) 
	{
		lv_timer_resume(Timer_Scr_Peer);
	}
	else 
	{
		Timer_Scr_Peer = lv_timer_create(Scr_Peer_Timer_update, 100,  &user_data);
	}
}
void Scr_Peer_unloaded(lv_event_t * e)
{
    if (Timer_Scr_Peer) lv_timer_del(Timer_Scr_Peer);
	Timer_Scr_Peer = NULL;
}
void Scr_Peer_Timer_update(lv_timer_t * timer)
{
    if ((TSLastClickPeer != -1) && (millis() - TSLastClickPeer > 1000))
	{
		
		TSLastClickPeer = -1;
	}	
	if (ActivePeer) 
    {
		Serial.printf("Scr_Peer_Timer_update: ActivePeer is %s\n\r", ActivePeer->GetName());
		char buf[50];
		if ((ActivePeer->GetTSLastSeen() == 0) or (millis()- ActivePeer->GetTSLastSeen() > OFFLINE_INTERVAL))
		{
			strcpy(buf, "#f00000 ");
			strcat(buf, ActivePeer->GetName());
			strcat(buf, "#");
		}
		else
		{
			strcpy(buf, ActivePeer->GetName());
		}
		
		lv_label_set_text(objects.lbl_peer_scrname, buf);	
		
        if (ActivePeer->GetSleepMode()) {
			lv_obj_add_state(objects.btn_peer_sleep, LV_STATE_CHECKED);
		}
		else {
			lv_obj_clear_state(objects.btn_peer_sleep, LV_STATE_CHECKED);
		}
		
        if (ActivePeer->GetPairMode()) {
			lv_obj_add_state(objects.btn_peer_pair, LV_STATE_CHECKED);
		}
		else {
			lv_obj_clear_state(objects.btn_peer_pair, LV_STATE_CHECKED);
		}
    }
    else 
    {
        lv_label_set_text(objects.lbl_peer_scrname, "No Peer");
        lv_obj_clear_state(objects.btn_peer_sleep, LV_STATE_CHECKED);
        lv_obj_clear_state(objects.btn_peer_pair, LV_STATE_CHECKED);
	}

}
void Btn_Peer_Next_clicked(lv_event_t * e)
{
	ActivePeer = FindNextPeer(ActivePeer, MODULE_ALL, CIRCULAR); 
	if (ActivePeer) Scr_Peer_Timer_update(NULL);
}
void Btn_Peer_Prev_clicked(lv_event_t * e)
{
	ActivePeer = FindPrevPeer(ActivePeer, MODULE_ALL, CIRCULAR); 
	if (ActivePeer) Scr_Peer_Timer_update(NULL);
}
void Btn_Peer_Up_clicked(lv_event_t * e)
{
	lv_scr_load_anim(objects.scr_settings, MY_ANIM, MY_ANIM_TIME, 0, false);
}
void Btn_Peer_System_clicked(lv_event_t * e)
{
    //if (ActivePeer) lv_scr_load_anim(objects.scr_system, MY_ANIM, MY_ANIM_TIME, 0, false);
}
void Btn_Peer_Volt_clicked(lv_event_t * e)
{
    if (ActivePeer) lv_scr_load_anim(objects.scr_volt, MY_ANIM, MY_ANIM_TIME, 0, false);
}
void Btn_Peer_Eichen_clicked(lv_event_t * e)
{
    if (ActivePeer) lv_scr_load_anim(objects.scr_eichen, MY_ANIM, MY_ANIM_TIME, 0, false);
}
void Btn_Peer_Restart_clicked(lv_event_t * e)
{
    if (ActivePeer) SendCommand(ActivePeer, SEND_CMD_RESTART);
}
void Btn_Peer_Sleep_clicked(lv_event_t * e)
{
    if (ActivePeer) SendCommand(ActivePeer, SEND_CMD_SLEEPMODE_TOGGLE);
}
void Btn_Peer_Pair_clicked(lv_event_t * e)
{
    if (ActivePeer) SendCommand(ActivePeer, SEND_CMD_PAIRMODE_TOGGLE);
}
void Btn_Peer_Reset_clicked(lv_event_t * e)
{
    if (ActivePeer) SendCommand(ActivePeer, SEND_CMD_RESET);
}
void Btn_Peer_Delete_clicked(lv_event_t * e)
{
    if (ActivePeer) DeletePeer(ActivePeer);
    ActivePeer = NULL;
    lv_scr_load_anim(objects.scr_start, MY_ANIM, MY_ANIM_TIME, 0, false);
}
#pragma endregion Scr_Peer
#pragma region Scr_Eichen
void Scr_Eichen_loaded(lv_event_t * e)
{
	if (ActivePeer) lv_label_set_text(objects.lbl_eichen_scrname, ActivePeer->GetName());
	else lv_scr_load_anim(objects.scr_peer, MY_ANIM, MY_ANIM_TIME, 0, false);
}
void Scr_Eichen_unloaded(lv_event_t * e)
{
}
void Btn_Eichen_Eichen_clicked(lv_event_t * e)
{
    if (ActivePeer) 
    {
        CalibAmp();
        lv_scr_load_anim(objects.scr_peer, MY_ANIM, MY_ANIM_TIME, 0, false);
    }
}
#pragma endregion Scr_Eichen
#pragma region Scr_Volt
void Scr_Volt_loaded(lv_event_t * e)
{
    if (ActivePeer) lv_label_set_text(objects.lbl_volt_scrname, "12.00");
}
void Btn_Volt_Increase_clicked(lv_event_t * e)
{
	if (ActivePeer) 
	{
		float volt = atof(lv_label_get_text(objects.lbl_volt_volt_value));
		volt += 0.1;
		lv_label_set_text_fmt(objects.lbl_volt_volt_value, "%.2f", volt);
	}
}
void Btn_Volt_Decrease_clicked(lv_event_t * e)
{
	if (ActivePeer) 
	{
		float volt = atof(lv_label_get_text(objects.lbl_volt_volt_value));
		volt -= 0.1;
		lv_label_set_text_fmt(objects.lbl_volt_volt_value, "%.2f", volt);
	}
}
void Btn_Volt_Save_clicked(lv_event_t * e)
{
    if (ActivePeer) {
        float volt = atoi(lv_label_get_text(objects.lbl_volt_volt_value));
        if (Module.GetDebugMode()) ShowMessageBox("Calibrating voltage to", lv_label_get_text(objects.lbl_volt_volt_value), 1000, 200);
		CalibVolt(volt);
		
    }
    lv_scr_load_anim(objects.scr_peer, MY_ANIM, MY_ANIM_TIME, 1000, false);
}
void Scr_Volt_unloaded(lv_event_t * e)
{
}
#pragma endregion Scr_Volt
#pragma region Scr_Settings
lv_timer_t *Timer_Scr_Settings = NULL;
void Scr_Settings_Timer_update(lv_timer_t *timer)
{
    if (Module.GetPairMode()) 
    {
        lv_obj_add_state(objects.btn_set_pair, LV_STATE_CHECKED);
    }
    else 
    {
        lv_obj_clear_state(objects.btn_set_peers, LV_STATE_CHECKED);
    }
    if (Module.GetChanged()) 
    {
        lv_obj_add_state(objects.btn_set_save, LV_STATE_CHECKED);
    }
    else 
    {
        lv_obj_clear_state(objects.btn_set_save, LV_STATE_CHECKED);
    }
    if (WebServerActive) 
    {
        lv_obj_add_state(objects.btn_set_websvr, LV_STATE_CHECKED);
    }
    else 
    {
        lv_obj_clear_state(objects.btn_set_websvr, LV_STATE_CHECKED);
    }

}
void Scr_Settings_loaded(lv_event_t * e)
{
    uint32_t user_data = 10;
	if (Timer_Scr_Settings) 
		{
			lv_timer_resume(Timer_Scr_Settings);
		}
		else 
		{
			Timer_Scr_Settings = lv_timer_create(Scr_Settings_Timer_update, 500,  &user_data);
		}
}
void Scr_Settings_unloaded(lv_event_t * e)
{
    if (Timer_Scr_Settings) lv_timer_del(Timer_Scr_Settings);
	Timer_Scr_Settings = NULL;
}   
void Btn_Settings_Restart_clicked(lv_event_t * e)
{
	ESP.restart();
}	
void Btn_Settings_Reset_clicked(lv_event_t * e)
{
}	
void Btn_Settings_Peers_clicked(lv_event_t * e)
{
	 lv_scr_load_anim(objects.scr_peer, MY_ANIM, MY_ANIM_TIME, 0, false);
}	
void Btn_Settings_Preferences_clicked(lv_event_t * e)
{
	 lv_scr_load_anim(objects.scr_preferences, MY_ANIM, MY_ANIM_TIME, 0, false);
}	
void Btn_Settings_Pair_clicked(lv_event_t * e)
{
	TogglePairMode();
}	
void Btn_Settings_WebSvr_clicked(lv_event_t * e)
{
	ToggleWebServer();
	if (WebServerActive) ShowMessageBox("Webserver is", "ON",  1000, 200);
	else				 ShowMessageBox("Webserver is", "OFF", 1000, 200);
}	
void Btn_Settings_Save_clicked(lv_event_t * e)
{
    SavePeers();
	Module.SetChanged(false);
	char buf1[10]  = "";
	char buf2[100] = "free entries: ";

	preferences.begin("JeepifyPeers", true);
    	itoa(preferences.freeEntries(), buf1, 10);  
    preferences.end();
	strcat(buf2, buf1);
	
	if (Module.GetDebugMode()) ShowMessageBox("Saving complete...", buf2, 1000, 200);
}
#pragma endregion Scr_Settings
#pragma region Scr_Multi
lv_timer_t *Timer_Scr_Multi = NULL;

void Scr_Multi_Timer_update(lv_timer_t *timer)
{
    for (int Pos=0; Pos<PERIPH_PER_SCREEN; Pos++) 
		if (CompThingArray[Pos] && Screen[ActiveMultiScreen].GetPeriphId(Pos) >= 0) CompThingArray[Pos]->Update();
}
void Scr_Multi_ClearScreen(lv_event_t * e)
{
	if (Timer_Scr_Multi) lv_timer_pause(Timer_Scr_Multi);
	
	DEBUG3("Multi clearscreen begin\n\r");
	for (int Pos = 0; Pos<PERIPH_PER_SCREEN; Pos++)
	{
		if (CompThingArray[Pos])
		{
			DEBUG3("lösche: Pos %d, PeriphName=%s\n\r", Pos, CompThingArray[Pos]->GetPeriph() ? CompThingArray[Pos]->GetPeriph()->GetName() : "NULL");
			delete CompThingArray[Pos];
			CompThingArray[Pos] = NULL;
		}
	}
	lv_obj_invalidate(lv_scr_act());
	DEBUG3("Ende Multi-clearscreen\n\r");
	if (Timer_Scr_Multi) lv_timer_resume(Timer_Scr_Multi);
}
void Scr_Multi_FillScreen(lv_event_t * e)
{
	lv_label_set_text(objects.lbl_multi_scrname, Screen[ActiveMultiScreen].GetName());
					
	for (int Pos=0; Pos<PERIPH_PER_SCREEN; Pos++)
	{
		int x; int y;
		
		switch (Pos) {
			case 0: x= (int)-SCREEN_RES_HOR/5; y=(int)-SCREEN_RES_VER/4.7; break;
			case 1: x= (int) SCREEN_RES_HOR/5; y=(int)-SCREEN_RES_VER/4.7; break;
			case 2: x= (int)-SCREEN_RES_HOR/5; y=(int) SCREEN_RES_VER/5.3; break;
			case 3: x= (int) SCREEN_RES_HOR/5; y=(int) SCREEN_RES_VER/5.3; break;
		}

		PeriphClass *Periph =  Screen[ActiveMultiScreen].GetPeriph(Pos);
		if (Periph)
		{
			DEBUG3("Pos: %u, PeriphName:%s\n\r", Pos, Periph->GetName());
		
			lv_obj_add_flag(lv_obj_get_child(objects.cnt_multi, Pos), LV_OBJ_FLAG_HIDDEN);
			
			if (CompThingArray[Pos]) 
			{
				delete CompThingArray[Pos];
				CompThingArray[Pos] = NULL;
			}

			if (Screen[ActiveMultiScreen].GetPrimToShow(Pos) == PRIM_SWITCH)
			{
				DEBUG3("erstelle: Setup x:%u, y:%u, Pos:%u\n\r", x, y, Pos);
				CompThingArray[Pos] = new CompButton;
				CompThingArray[Pos]->Setup(objects.scr_multi, x, y, Pos, 1, Periph, Scr_Multi_clicked);
				CompThingArray[Pos]->Update();
			}
			else if (Screen[ActiveMultiScreen].GetPrimToShow(Pos) == PRIM_VOLT or
			         Screen[ActiveMultiScreen].GetPrimToShow(Pos) == PRIM_AMP or
				     Screen[ActiveMultiScreen].GetPrimToShow(Pos) == PRIM_WATT)
			{	
				CompThingArray[Pos] = new CompSensor;
				CompThingArray[Pos]->Setup(objects.scr_multi, x, y, Pos, 1, Periph, Scr_Multi_clicked);
				CompThingArray[Pos]->Update();
			}
		}
		else
		{
			lv_obj_clear_flag(lv_obj_get_child(objects.cnt_multi, Pos), LV_OBJ_FLAG_HIDDEN);
			CompThingArray[Pos] = NULL;
			DEBUG3("Pos: %u, no Periph\n\r", Pos);
		}
	}
}
void Scr_Multi_loaded(lv_event_t * e)
{
	static uint32_t user_data = 10;
    DEBUG3("Multi-loaded beginnr");
	Scr_Multi_FillScreen(e);
	
	if (Timer_Scr_Multi) 
	{
		lv_timer_resume(Timer_Scr_Multi);
	}
	else 
	{
		Timer_Scr_Multi = lv_timer_create(Scr_Multi_Timer_update, 100,  &user_data);
	}
	ActiveScreen = &Screen[ActiveMultiScreen];
}
void Scr_Multi_unloaded(lv_event_t * e)
{
	if (Timer_Scr_Multi) lv_timer_del(Timer_Scr_Multi);
	Timer_Scr_Multi = NULL;

	Scr_Multi_ClearScreen(e);
	
	DEBUG3("Ende Multi unloaded\n\r");

}
void Btn_Multi_Next_clicked(lv_event_t * e)
{
	Scr_Multi_ClearScreen(e);
	ActiveMultiScreen++;
	if (ActiveMultiScreen == MULTI_SCREENS) ActiveMultiScreen = 0;
	Scr_Multi_FillScreen(e);
}
void Btn_Multi_Prev_clicked(lv_event_t * e)
{
	Scr_Multi_ClearScreen(e);
	ActiveMultiScreen--;
	if (ActiveMultiScreen == -1) ActiveMultiScreen = MULTI_SCREENS-1;
	Scr_Multi_FillScreen(e);
}
void Btn_Multi_Up_clicked(lv_event_t * e)
{
	lv_scr_load_anim(objects.scr_start, MY_ANIM, MY_ANIM_TIME, 0, false);
}
void Btn_Multi_Change_Pos(int Pos)
{	
	if (PeriphList.size() > 0) 
	{
		Scr_Multi_ClearScreen(NULL);
		MultiPosToChange = Pos;
		ActiveScreen = &Screen[ActiveMultiScreen];
		lv_scr_load_anim(objects.scr_periphchoice, MY_ANIM, MY_ANIM_TIME, 0, false);
	}
}
void Btn_Multi1_clicked(lv_event_t * e) { Btn_Multi_Change_Pos(0); }
void Btn_Multi2_clicked(lv_event_t * e) { Btn_Multi_Change_Pos(1); }
void Btn_Multi3_clicked(lv_event_t * e) { Btn_Multi_Change_Pos(2); }
void Btn_Multi4_clicked(lv_event_t * e) { Btn_Multi_Change_Pos(3); }	
void Scr_Multi_clicked(lv_event_t * e) //Handler für picoButtons und picoMeter
{
	lv_event_code_t event_code = lv_event_get_code(e);
	lv_obj_t * target          = lv_event_get_target(e); 
	CompThing *TargetCompThing = (CompThing *) lv_obj_get_user_data(target);
	PeriphClass *Periph        = NULL;

	if (!TargetCompThing) return;

	Periph = TargetCompThing->GetPeriph();
	MultiPosToChange = TargetCompThing->GetPos();
	
	if (event_code == LV_EVENT_LONG_PRESSED)
	{
		DEBUG3("Scr_Multi_longclicked: Periph=%s, Pos=%d\n\r", Periph->GetName(), MultiPosToChange);
		Btn_Multi_Change_Pos(MultiPosToChange);
    }
	else if (event_code == LV_EVENT_CLICKED) 
	{
		DEBUG3("Scr_Multi_clicked: Periph=%s, Pos=%d\n\r", Periph->GetName(), MultiPosToChange);
	
		if (Screen[ActiveMultiScreen].GetPrimToShow(MultiPosToChange) == PRIM_SWITCH)
		{
			Periph->SetChanged(true);
			
			if (lv_obj_get_state(target) == LV_IMGBTN_STATE_DISABLED) 		  Periph->SetValue(0.0);
			if (lv_obj_get_state(target) == LV_IMGBTN_STATE_CHECKED_RELEASED) Periph->SetValue(1.0);
			
			ToggleSwitch(Periph);
		}
		else 
		{
			ActivePeriphSensor = Periph;
			ActivePeer   = PeerOf(Periph);
			lv_scr_load_anim(objects.scr_meter, MY_ANIM, MY_ANIM_TIME, 0, false);
		}
		
    }	
}
#pragma endregion Scr_Multi