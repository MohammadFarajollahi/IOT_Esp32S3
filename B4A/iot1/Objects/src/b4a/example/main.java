package b4a.example;


import anywheresoftware.b4a.B4AMenuItem;
import android.app.Activity;
import android.os.Bundle;
import anywheresoftware.b4a.BA;
import anywheresoftware.b4a.BALayout;
import anywheresoftware.b4a.B4AActivity;
import anywheresoftware.b4a.ObjectWrapper;
import anywheresoftware.b4a.objects.ActivityWrapper;
import java.lang.reflect.InvocationTargetException;
import anywheresoftware.b4a.B4AUncaughtException;
import anywheresoftware.b4a.debug.*;
import java.lang.ref.WeakReference;

public class main extends Activity implements B4AActivity{
	public static main mostCurrent;
	static boolean afterFirstLayout;
	static boolean isFirst = true;
    private static boolean processGlobalsRun = false;
	BALayout layout;
	public static BA processBA;
	BA activityBA;
    ActivityWrapper _activity;
    java.util.ArrayList<B4AMenuItem> menuItems;
	public static final boolean fullScreen = false;
	public static final boolean includeTitle = false;
    public static WeakReference<Activity> previousOne;
    public static boolean dontPause;

	@Override
	public void onCreate(Bundle savedInstanceState) {
		super.onCreate(savedInstanceState);
        mostCurrent = this;
		if (processBA == null) {
			processBA = new BA(this.getApplicationContext(), null, null, "b4a.example", "b4a.example.main");
			processBA.loadHtSubs(this.getClass());
	        float deviceScale = getApplicationContext().getResources().getDisplayMetrics().density;
	        BALayout.setDeviceScale(deviceScale);
            
		}
		else if (previousOne != null) {
			Activity p = previousOne.get();
			if (p != null && p != this) {
                BA.LogInfo("Killing previous instance (main).");
				p.finish();
			}
		}
        processBA.setActivityPaused(true);
        processBA.runHook("oncreate", this, null);
		if (!includeTitle) {
        	this.getWindow().requestFeature(android.view.Window.FEATURE_NO_TITLE);
        }
        if (fullScreen) {
        	getWindow().setFlags(android.view.WindowManager.LayoutParams.FLAG_FULLSCREEN,   
        			android.view.WindowManager.LayoutParams.FLAG_FULLSCREEN);
        }
		
        processBA.sharedProcessBA.activityBA = null;
		layout = new BALayout(this);
		setContentView(layout);
		afterFirstLayout = false;
        WaitForLayout wl = new WaitForLayout();
        if (anywheresoftware.b4a.objects.ServiceHelper.StarterHelper.startFromActivity(this, processBA, wl, false))
		    BA.handler.postDelayed(wl, 5);

	}
	static class WaitForLayout implements Runnable {
		public void run() {
			if (afterFirstLayout)
				return;
			if (mostCurrent == null)
				return;
            
			if (mostCurrent.layout.getWidth() == 0) {
				BA.handler.postDelayed(this, 5);
				return;
			}
			mostCurrent.layout.getLayoutParams().height = mostCurrent.layout.getHeight();
			mostCurrent.layout.getLayoutParams().width = mostCurrent.layout.getWidth();
			afterFirstLayout = true;
			mostCurrent.afterFirstLayout();
		}
	}
	private void afterFirstLayout() {
        if (this != mostCurrent)
			return;
		activityBA = new BA(this, layout, processBA, "b4a.example", "b4a.example.main");
        
        processBA.sharedProcessBA.activityBA = new java.lang.ref.WeakReference<BA>(activityBA);
        anywheresoftware.b4a.objects.ViewWrapper.lastId = 0;
        _activity = new ActivityWrapper(activityBA, "activity");
        anywheresoftware.b4a.Msgbox.isDismissing = false;
        if (BA.isShellModeRuntimeCheck(processBA)) {
			if (isFirst)
				processBA.raiseEvent2(null, true, "SHELL", false);
			processBA.raiseEvent2(null, true, "CREATE", true, "b4a.example.main", processBA, activityBA, _activity, anywheresoftware.b4a.keywords.Common.Density, mostCurrent);
			_activity.reinitializeForShell(activityBA, "activity");
		}
        initializeProcessGlobals();		
        initializeGlobals();
        
        BA.LogInfo("** Activity (main) Create " + (isFirst ? "(first time)" : "") + " **");
        processBA.raiseEvent2(null, true, "activity_create", false, isFirst);
		isFirst = false;
		if (this != mostCurrent)
			return;
        processBA.setActivityPaused(false);
        BA.LogInfo("** Activity (main) Resume **");
        processBA.raiseEvent(null, "activity_resume");
        if (android.os.Build.VERSION.SDK_INT >= 11) {
			try {
				android.app.Activity.class.getMethod("invalidateOptionsMenu").invoke(this,(Object[]) null);
			} catch (Exception e) {
				e.printStackTrace();
			}
		}

	}
	public void addMenuItem(B4AMenuItem item) {
		if (menuItems == null)
			menuItems = new java.util.ArrayList<B4AMenuItem>();
		menuItems.add(item);
	}
	@Override
	public boolean onCreateOptionsMenu(android.view.Menu menu) {
		super.onCreateOptionsMenu(menu);
        try {
            if (processBA.subExists("activity_actionbarhomeclick")) {
                Class.forName("android.app.ActionBar").getMethod("setHomeButtonEnabled", boolean.class).invoke(
                    getClass().getMethod("getActionBar").invoke(this), true);
            }
        } catch (Exception e) {
            e.printStackTrace();
        }
        if (processBA.runHook("oncreateoptionsmenu", this, new Object[] {menu}))
            return true;
		if (menuItems == null)
			return false;
		for (B4AMenuItem bmi : menuItems) {
			android.view.MenuItem mi = menu.add(bmi.title);
			if (bmi.drawable != null)
				mi.setIcon(bmi.drawable);
            if (android.os.Build.VERSION.SDK_INT >= 11) {
				try {
                    if (bmi.addToBar) {
				        android.view.MenuItem.class.getMethod("setShowAsAction", int.class).invoke(mi, 1);
                    }
				} catch (Exception e) {
					e.printStackTrace();
				}
			}
			mi.setOnMenuItemClickListener(new B4AMenuItemsClickListener(bmi.eventName.toLowerCase(BA.cul)));
		}
        
		return true;
	}   
 @Override
 public boolean onOptionsItemSelected(android.view.MenuItem item) {
    if (item.getItemId() == 16908332) {
        processBA.raiseEvent(null, "activity_actionbarhomeclick");
        return true;
    }
    else
        return super.onOptionsItemSelected(item); 
}
@Override
 public boolean onPrepareOptionsMenu(android.view.Menu menu) {
    super.onPrepareOptionsMenu(menu);
    processBA.runHook("onprepareoptionsmenu", this, new Object[] {menu});
    return true;
    
 }
 protected void onStart() {
    super.onStart();
    processBA.runHook("onstart", this, null);
}
 protected void onStop() {
    super.onStop();
    processBA.runHook("onstop", this, null);
}
    public void onWindowFocusChanged(boolean hasFocus) {
       super.onWindowFocusChanged(hasFocus);
       if (processBA.subExists("activity_windowfocuschanged"))
           processBA.raiseEvent2(null, true, "activity_windowfocuschanged", false, hasFocus);
    }
	private class B4AMenuItemsClickListener implements android.view.MenuItem.OnMenuItemClickListener {
		private final String eventName;
		public B4AMenuItemsClickListener(String eventName) {
			this.eventName = eventName;
		}
		public boolean onMenuItemClick(android.view.MenuItem item) {
			processBA.raiseEventFromUI(item.getTitle(), eventName + "_click");
			return true;
		}
	}
    public static Class<?> getObject() {
		return main.class;
	}
    private Boolean onKeySubExist = null;
    private Boolean onKeyUpSubExist = null;
	@Override
	public boolean onKeyDown(int keyCode, android.view.KeyEvent event) {
        if (processBA.runHook("onkeydown", this, new Object[] {keyCode, event}))
            return true;
		if (onKeySubExist == null)
			onKeySubExist = processBA.subExists("activity_keypress");
		if (onKeySubExist) {
			if (keyCode == anywheresoftware.b4a.keywords.constants.KeyCodes.KEYCODE_BACK &&
					android.os.Build.VERSION.SDK_INT >= 18) {
				HandleKeyDelayed hk = new HandleKeyDelayed();
				hk.kc = keyCode;
				BA.handler.post(hk);
				return true;
			}
			else {
				boolean res = new HandleKeyDelayed().runDirectly(keyCode);
				if (res)
					return true;
			}
		}
		return super.onKeyDown(keyCode, event);
	}
	private class HandleKeyDelayed implements Runnable {
		int kc;
		public void run() {
			runDirectly(kc);
		}
		public boolean runDirectly(int keyCode) {
			Boolean res =  (Boolean)processBA.raiseEvent2(_activity, false, "activity_keypress", false, keyCode);
			if (res == null || res == true) {
                return true;
            }
            else if (keyCode == anywheresoftware.b4a.keywords.constants.KeyCodes.KEYCODE_BACK) {
				finish();
				return true;
			}
            return false;
		}
		
	}
    @Override
	public boolean onKeyUp(int keyCode, android.view.KeyEvent event) {
        if (processBA.runHook("onkeyup", this, new Object[] {keyCode, event}))
            return true;
		if (onKeyUpSubExist == null)
			onKeyUpSubExist = processBA.subExists("activity_keyup");
		if (onKeyUpSubExist) {
			Boolean res =  (Boolean)processBA.raiseEvent2(_activity, false, "activity_keyup", false, keyCode);
			if (res == null || res == true)
				return true;
		}
		return super.onKeyUp(keyCode, event);
	}
	@Override
	public void onNewIntent(android.content.Intent intent) {
        super.onNewIntent(intent);
		this.setIntent(intent);
        processBA.runHook("onnewintent", this, new Object[] {intent});
	}
    @Override 
	public void onPause() {
		super.onPause();
        if (_activity == null)
            return;
        if (this != mostCurrent)
			return;
		anywheresoftware.b4a.Msgbox.dismiss(true);
        if (!dontPause)
            BA.LogInfo("** Activity (main) Pause, UserClosed = " + activityBA.activity.isFinishing() + " **");
        else
            BA.LogInfo("** Activity (main) Pause event (activity is not paused). **");
        if (mostCurrent != null)
            processBA.raiseEvent2(_activity, true, "activity_pause", false, activityBA.activity.isFinishing());		
        if (!dontPause) {
            processBA.setActivityPaused(true);
            mostCurrent = null;
        }

        if (!activityBA.activity.isFinishing())
			previousOne = new WeakReference<Activity>(this);
        anywheresoftware.b4a.Msgbox.isDismissing = false;
        processBA.runHook("onpause", this, null);
	}

	@Override
	public void onDestroy() {
        super.onDestroy();
		previousOne = null;
        processBA.runHook("ondestroy", this, null);
	}
    @Override 
	public void onResume() {
		super.onResume();
        mostCurrent = this;
        anywheresoftware.b4a.Msgbox.isDismissing = false;
        if (activityBA != null) { //will be null during activity create (which waits for AfterLayout).
        	ResumeMessage rm = new ResumeMessage(mostCurrent);
        	BA.handler.post(rm);
        }
        processBA.runHook("onresume", this, null);
	}
    private static class ResumeMessage implements Runnable {
    	private final WeakReference<Activity> activity;
    	public ResumeMessage(Activity activity) {
    		this.activity = new WeakReference<Activity>(activity);
    	}
		public void run() {
            main mc = mostCurrent;
			if (mc == null || mc != activity.get())
				return;
			processBA.setActivityPaused(false);
            BA.LogInfo("** Activity (main) Resume **");
            if (mc != mostCurrent)
                return;
		    processBA.raiseEvent(mc._activity, "activity_resume", (Object[])null);
		}
    }
	@Override
	protected void onActivityResult(int requestCode, int resultCode,
	      android.content.Intent data) {
		processBA.onActivityResult(requestCode, resultCode, data);
        processBA.runHook("onactivityresult", this, new Object[] {requestCode, resultCode});
	}
	private static void initializeGlobals() {
		processBA.raiseEvent2(null, true, "globals", false, (Object[])null);
	}
    public void onRequestPermissionsResult(int requestCode,
        String permissions[], int[] grantResults) {
        for (int i = 0;i < permissions.length;i++) {
            Object[] o = new Object[] {permissions[i], grantResults[i] == 0};
            processBA.raiseEventFromDifferentThread(null,null, 0, "activity_permissionresult", true, o);
        }
            
    }

public anywheresoftware.b4a.keywords.Common __c = null;
public static anywheresoftware.b4a.objects.SocketWrapper.UDPSocket _udp = null;
public static String _masterip = "";
public static int _masterport = 0;
public static anywheresoftware.b4a.objects.Timer _timer1 = null;
public anywheresoftware.b4a.objects.ButtonWrapper _button2 = null;
public anywheresoftware.b4a.objects.LabelWrapper _label1 = null;
public anywheresoftware.b4a.objects.ButtonWrapper _btnslave2 = null;
public anywheresoftware.b4a.objects.LabelWrapper _lblserver = null;
public anywheresoftware.b4a.objects.ButtonWrapper _button3 = null;
public anywheresoftware.b4a.objects.drawable.BitmapDrawable _bmp = null;
public anywheresoftware.b4a.objects.LabelWrapper _lblslaves = null;
public static byte _out1state = (byte)0;
public static byte _out2state = (byte)0;
public anywheresoftware.b4a.objects.ButtonWrapper _button1 = null;
public anywheresoftware.b4a.objects.ButtonWrapper _button4 = null;
public anywheresoftware.b4a.objects.ButtonWrapper _button5 = null;
public anywheresoftware.b4a.objects.ButtonWrapper _button6 = null;
public anywheresoftware.b4a.objects.ButtonWrapper _button7 = null;
public anywheresoftware.b4a.objects.LabelWrapper _label9 = null;
public anywheresoftware.b4a.objects.LabelWrapper _label10 = null;
public anywheresoftware.b4a.objects.LabelWrapper _label11 = null;
public anywheresoftware.b4a.objects.LabelWrapper _label12 = null;
public anywheresoftware.b4a.objects.LabelWrapper _label13 = null;
public anywheresoftware.b4a.objects.LabelWrapper _label14 = null;
public anywheresoftware.b4a.objects.LabelWrapper _label15 = null;
public anywheresoftware.b4a.objects.LabelWrapper _label16 = null;
public anywheresoftware.b4a.objects.ButtonWrapper _btnsetting = null;
public static byte _checktime = (byte)0;
public anywheresoftware.b4a.objects.LabelWrapper _label17 = null;
public static byte _firstcheck = (byte)0;
public static byte _timeread = (byte)0;
public static String _servarname = "";
public anywheresoftware.b4a.objects.ButtonWrapper _button8 = null;
public b4a.example.starter _starter = null;
public b4a.example.setting _setting = null;

public static boolean isAnyActivityVisible() {
    boolean vis = false;
vis = vis | (main.mostCurrent != null);
vis = vis | (setting.mostCurrent != null);
return vis;}
public static String  _activity_create(boolean _firsttime) throws Exception{
 //BA.debugLineNum = 59;BA.debugLine="Sub Activity_Create(FirstTime As Boolean)";
 //BA.debugLineNum = 60;BA.debugLine="Activity.LoadLayout(\"Layout\")";
mostCurrent._activity.LoadLayout("Layout",mostCurrent.activityBA);
 //BA.debugLineNum = 62;BA.debugLine="bmp.Initialize(LoadBitmap(File.DirAssets, \"off_bu";
mostCurrent._bmp.Initialize((android.graphics.Bitmap)(anywheresoftware.b4a.keywords.Common.LoadBitmap(anywheresoftware.b4a.keywords.Common.File.getDirAssets(),"off_button.png").getObject()));
 //BA.debugLineNum = 63;BA.debugLine="Button1.Background = bmp";
mostCurrent._button1.setBackground((android.graphics.drawable.Drawable)(mostCurrent._bmp.getObject()));
 //BA.debugLineNum = 64;BA.debugLine="btnSlave2.Background = bmp";
mostCurrent._btnslave2.setBackground((android.graphics.drawable.Drawable)(mostCurrent._bmp.getObject()));
 //BA.debugLineNum = 65;BA.debugLine="Button2.Background = bmp";
mostCurrent._button2.setBackground((android.graphics.drawable.Drawable)(mostCurrent._bmp.getObject()));
 //BA.debugLineNum = 66;BA.debugLine="Button3.Background = bmp";
mostCurrent._button3.setBackground((android.graphics.drawable.Drawable)(mostCurrent._bmp.getObject()));
 //BA.debugLineNum = 67;BA.debugLine="Button4.Background = bmp";
mostCurrent._button4.setBackground((android.graphics.drawable.Drawable)(mostCurrent._bmp.getObject()));
 //BA.debugLineNum = 68;BA.debugLine="Button5.Background = bmp";
mostCurrent._button5.setBackground((android.graphics.drawable.Drawable)(mostCurrent._bmp.getObject()));
 //BA.debugLineNum = 69;BA.debugLine="Button6.Background = bmp";
mostCurrent._button6.setBackground((android.graphics.drawable.Drawable)(mostCurrent._bmp.getObject()));
 //BA.debugLineNum = 70;BA.debugLine="Button7.Background = bmp";
mostCurrent._button7.setBackground((android.graphics.drawable.Drawable)(mostCurrent._bmp.getObject()));
 //BA.debugLineNum = 72;BA.debugLine="udp.Initialize(\"UDP\", 5606, 13000)   ' پورت دریاف";
_udp.Initialize(processBA,"UDP",(int) (5606),(int) (13000));
 //BA.debugLineNum = 73;BA.debugLine="Timer1.Initialize(\"Timer1\" , 1500) ' menu_timer";
_timer1.Initialize(processBA,"Timer1",(long) (1500));
 //BA.debugLineNum = 74;BA.debugLine="Timer1.Enabled = True";
_timer1.setEnabled(anywheresoftware.b4a.keywords.Common.True);
 //BA.debugLineNum = 75;BA.debugLine="SendCommandToMaster(\"Android check\")";
_sendcommandtomaster("Android check");
 //BA.debugLineNum = 76;BA.debugLine="End Sub";
return "";
}
public static String  _activity_pause(boolean _userclosed) throws Exception{
 //BA.debugLineNum = 82;BA.debugLine="Sub Activity_Pause (UserClosed As Boolean)";
 //BA.debugLineNum = 84;BA.debugLine="End Sub";
return "";
}
public static String  _activity_resume() throws Exception{
 //BA.debugLineNum = 78;BA.debugLine="Sub Activity_Resume";
 //BA.debugLineNum = 80;BA.debugLine="End Sub";
return "";
}
public static String  _btnsetting_click() throws Exception{
 //BA.debugLineNum = 304;BA.debugLine="Private Sub btnSetting_Click";
 //BA.debugLineNum = 306;BA.debugLine="End Sub";
return "";
}
public static String  _btnslave2_click() throws Exception{
 //BA.debugLineNum = 262;BA.debugLine="Private Sub btnSlave2_Click";
 //BA.debugLineNum = 263;BA.debugLine="If out2State = 0 Then";
if (_out2state==0) { 
 //BA.debugLineNum = 264;BA.debugLine="out2State = 1";
_out2state = (byte) (1);
 //BA.debugLineNum = 265;BA.debugLine="SendCommandToMaster(\"Out2 On\")";
_sendcommandtomaster("Out2 On");
 //BA.debugLineNum = 266;BA.debugLine="bmp.Initialize(LoadBitmap(File.DirAssets, \"on_bu";
mostCurrent._bmp.Initialize((android.graphics.Bitmap)(anywheresoftware.b4a.keywords.Common.LoadBitmap(anywheresoftware.b4a.keywords.Common.File.getDirAssets(),"on_button.png").getObject()));
 //BA.debugLineNum = 267;BA.debugLine="btnSlave2.Background = bmp";
mostCurrent._btnslave2.setBackground((android.graphics.drawable.Drawable)(mostCurrent._bmp.getObject()));
 }else {
 //BA.debugLineNum = 269;BA.debugLine="SendCommandToMaster(\"Out2 Off\")";
_sendcommandtomaster("Out2 Off");
 //BA.debugLineNum = 270;BA.debugLine="out2State = 0";
_out2state = (byte) (0);
 //BA.debugLineNum = 271;BA.debugLine="bmp.Initialize(LoadBitmap(File.DirAssets, \"off_b";
mostCurrent._bmp.Initialize((android.graphics.Bitmap)(anywheresoftware.b4a.keywords.Common.LoadBitmap(anywheresoftware.b4a.keywords.Common.File.getDirAssets(),"off_button.png").getObject()));
 //BA.debugLineNum = 272;BA.debugLine="btnSlave2.Background = bmp";
mostCurrent._btnslave2.setBackground((android.graphics.drawable.Drawable)(mostCurrent._bmp.getObject()));
 };
 //BA.debugLineNum = 274;BA.debugLine="End Sub";
return "";
}
public static String  _button1_click() throws Exception{
 //BA.debugLineNum = 243;BA.debugLine="Private Sub Button1_Click";
 //BA.debugLineNum = 244;BA.debugLine="If out1State = 0 Then";
if (_out1state==0) { 
 //BA.debugLineNum = 245;BA.debugLine="timeRead = 0";
_timeread = (byte) (0);
 //BA.debugLineNum = 246;BA.debugLine="out1State = 1";
_out1state = (byte) (1);
 //BA.debugLineNum = 247;BA.debugLine="lblServer.Text = \"\"";
mostCurrent._lblserver.setText(BA.ObjectToCharSequence(""));
 //BA.debugLineNum = 248;BA.debugLine="SendCommandToMaster(\"Out1 On\")";
_sendcommandtomaster("Out1 On");
 //BA.debugLineNum = 249;BA.debugLine="bmp.Initialize(LoadBitmap(File.DirAssets, \"on_bu";
mostCurrent._bmp.Initialize((android.graphics.Bitmap)(anywheresoftware.b4a.keywords.Common.LoadBitmap(anywheresoftware.b4a.keywords.Common.File.getDirAssets(),"on_button.png").getObject()));
 //BA.debugLineNum = 250;BA.debugLine="Button1.Background = bmp";
mostCurrent._button1.setBackground((android.graphics.drawable.Drawable)(mostCurrent._bmp.getObject()));
 }else {
 //BA.debugLineNum = 252;BA.debugLine="timeRead = 0";
_timeread = (byte) (0);
 //BA.debugLineNum = 253;BA.debugLine="lblServer.Text = \"\"";
mostCurrent._lblserver.setText(BA.ObjectToCharSequence(""));
 //BA.debugLineNum = 254;BA.debugLine="SendCommandToMaster(\"Out1 Off\")";
_sendcommandtomaster("Out1 Off");
 //BA.debugLineNum = 255;BA.debugLine="out1State = 0";
_out1state = (byte) (0);
 //BA.debugLineNum = 256;BA.debugLine="bmp.Initialize(LoadBitmap(File.DirAssets, \"off_b";
mostCurrent._bmp.Initialize((android.graphics.Bitmap)(anywheresoftware.b4a.keywords.Common.LoadBitmap(anywheresoftware.b4a.keywords.Common.File.getDirAssets(),"off_button.png").getObject()));
 //BA.debugLineNum = 257;BA.debugLine="Button1.Background = bmp";
mostCurrent._button1.setBackground((android.graphics.drawable.Drawable)(mostCurrent._bmp.getObject()));
 };
 //BA.debugLineNum = 259;BA.debugLine="End Sub";
return "";
}
public static String  _button2_click() throws Exception{
 //BA.debugLineNum = 277;BA.debugLine="Private Sub Button2_Click";
 //BA.debugLineNum = 279;BA.debugLine="End Sub";
return "";
}
public static String  _button3_click() throws Exception{
 //BA.debugLineNum = 281;BA.debugLine="Private Sub Button3_Click";
 //BA.debugLineNum = 283;BA.debugLine="End Sub";
return "";
}
public static String  _button4_click() throws Exception{
 //BA.debugLineNum = 286;BA.debugLine="Private Sub Button4_Click";
 //BA.debugLineNum = 288;BA.debugLine="End Sub";
return "";
}
public static String  _button5_click() throws Exception{
 //BA.debugLineNum = 290;BA.debugLine="Private Sub Button5_Click";
 //BA.debugLineNum = 292;BA.debugLine="End Sub";
return "";
}
public static String  _button6_click() throws Exception{
 //BA.debugLineNum = 294;BA.debugLine="Private Sub Button6_Click";
 //BA.debugLineNum = 296;BA.debugLine="End Sub";
return "";
}
public static String  _button7_click() throws Exception{
 //BA.debugLineNum = 298;BA.debugLine="Private Sub Button7_Click";
 //BA.debugLineNum = 300;BA.debugLine="End Sub";
return "";
}
public static String  _button8_click() throws Exception{
 //BA.debugLineNum = 308;BA.debugLine="Private Sub Button8_Click";
 //BA.debugLineNum = 309;BA.debugLine="firstCheck = 1";
_firstcheck = (byte) (1);
 //BA.debugLineNum = 310;BA.debugLine="checkTime = 0";
_checktime = (byte) (0);
 //BA.debugLineNum = 311;BA.debugLine="lblServer.Text = \"Read Data\"";
mostCurrent._lblserver.setText(BA.ObjectToCharSequence("Read Data"));
 //BA.debugLineNum = 312;BA.debugLine="End Sub";
return "";
}
public static String  _globals() throws Exception{
 //BA.debugLineNum = 23;BA.debugLine="Sub Globals";
 //BA.debugLineNum = 25;BA.debugLine="Private Button2 As Button";
mostCurrent._button2 = new anywheresoftware.b4a.objects.ButtonWrapper();
 //BA.debugLineNum = 26;BA.debugLine="Private Label1 As Label";
mostCurrent._label1 = new anywheresoftware.b4a.objects.LabelWrapper();
 //BA.debugLineNum = 27;BA.debugLine="Private btnSlave2 As Button";
mostCurrent._btnslave2 = new anywheresoftware.b4a.objects.ButtonWrapper();
 //BA.debugLineNum = 28;BA.debugLine="Private lblServer As Label";
mostCurrent._lblserver = new anywheresoftware.b4a.objects.LabelWrapper();
 //BA.debugLineNum = 29;BA.debugLine="Private Button3 As Button";
mostCurrent._button3 = new anywheresoftware.b4a.objects.ButtonWrapper();
 //BA.debugLineNum = 30;BA.debugLine="Dim bmp As BitmapDrawable";
mostCurrent._bmp = new anywheresoftware.b4a.objects.drawable.BitmapDrawable();
 //BA.debugLineNum = 31;BA.debugLine="Private lblSlaves As Label";
mostCurrent._lblslaves = new anywheresoftware.b4a.objects.LabelWrapper();
 //BA.debugLineNum = 32;BA.debugLine="Dim out1State As Byte";
_out1state = (byte)0;
 //BA.debugLineNum = 33;BA.debugLine="Dim out2State As Byte";
_out2state = (byte)0;
 //BA.debugLineNum = 34;BA.debugLine="Private Button1 As Button";
mostCurrent._button1 = new anywheresoftware.b4a.objects.ButtonWrapper();
 //BA.debugLineNum = 35;BA.debugLine="Private Button4 As Button";
mostCurrent._button4 = new anywheresoftware.b4a.objects.ButtonWrapper();
 //BA.debugLineNum = 36;BA.debugLine="Private Button5 As Button";
mostCurrent._button5 = new anywheresoftware.b4a.objects.ButtonWrapper();
 //BA.debugLineNum = 37;BA.debugLine="Private Button6 As Button";
mostCurrent._button6 = new anywheresoftware.b4a.objects.ButtonWrapper();
 //BA.debugLineNum = 38;BA.debugLine="Private Button7 As Button";
mostCurrent._button7 = new anywheresoftware.b4a.objects.ButtonWrapper();
 //BA.debugLineNum = 39;BA.debugLine="Private Label9 As Label";
mostCurrent._label9 = new anywheresoftware.b4a.objects.LabelWrapper();
 //BA.debugLineNum = 40;BA.debugLine="Private Label10 As Label";
mostCurrent._label10 = new anywheresoftware.b4a.objects.LabelWrapper();
 //BA.debugLineNum = 41;BA.debugLine="Private Label11 As Label";
mostCurrent._label11 = new anywheresoftware.b4a.objects.LabelWrapper();
 //BA.debugLineNum = 42;BA.debugLine="Private Label12 As Label";
mostCurrent._label12 = new anywheresoftware.b4a.objects.LabelWrapper();
 //BA.debugLineNum = 43;BA.debugLine="Private Label13 As Label";
mostCurrent._label13 = new anywheresoftware.b4a.objects.LabelWrapper();
 //BA.debugLineNum = 44;BA.debugLine="Private Label14 As Label";
mostCurrent._label14 = new anywheresoftware.b4a.objects.LabelWrapper();
 //BA.debugLineNum = 45;BA.debugLine="Private Label15 As Label";
mostCurrent._label15 = new anywheresoftware.b4a.objects.LabelWrapper();
 //BA.debugLineNum = 46;BA.debugLine="Private Label16 As Label";
mostCurrent._label16 = new anywheresoftware.b4a.objects.LabelWrapper();
 //BA.debugLineNum = 47;BA.debugLine="Private btnSetting As Button";
mostCurrent._btnsetting = new anywheresoftware.b4a.objects.ButtonWrapper();
 //BA.debugLineNum = 48;BA.debugLine="Dim checkTime As Byte";
_checktime = (byte)0;
 //BA.debugLineNum = 49;BA.debugLine="Private Label17 As Label";
mostCurrent._label17 = new anywheresoftware.b4a.objects.LabelWrapper();
 //BA.debugLineNum = 50;BA.debugLine="Dim firstCheck As Byte";
_firstcheck = (byte)0;
 //BA.debugLineNum = 51;BA.debugLine="Dim timeRead As Byte";
_timeread = (byte)0;
 //BA.debugLineNum = 54;BA.debugLine="Dim ServarName As String";
mostCurrent._servarname = "";
 //BA.debugLineNum = 55;BA.debugLine="ServarName = \"IRAN 1\"";
mostCurrent._servarname = "IRAN 1";
 //BA.debugLineNum = 56;BA.debugLine="Private Button8 As Button";
mostCurrent._button8 = new anywheresoftware.b4a.objects.ButtonWrapper();
 //BA.debugLineNum = 57;BA.debugLine="End Sub";
return "";
}
public static String  _parsejson(String _json) throws Exception{
anywheresoftware.b4a.objects.collections.JSONParser _parser = null;
anywheresoftware.b4a.objects.collections.Map _root = null;
anywheresoftware.b4a.objects.collections.Map _device = null;
anywheresoftware.b4a.objects.collections.List _modules = null;
anywheresoftware.b4a.objects.collections.Map _m = null;
Object _datastr = null;
anywheresoftware.b4a.objects.collections.JSONParser _p2 = null;
anywheresoftware.b4a.objects.collections.Map _datamap = null;
String _temp = "";
 //BA.debugLineNum = 159;BA.debugLine="Sub ParseJson(json As String)";
 //BA.debugLineNum = 160;BA.debugLine="Try";
try { //BA.debugLineNum = 161;BA.debugLine="Dim parser As JSONParser";
_parser = new anywheresoftware.b4a.objects.collections.JSONParser();
 //BA.debugLineNum = 162;BA.debugLine="parser.Initialize(json)";
_parser.Initialize(_json);
 //BA.debugLineNum = 164;BA.debugLine="Dim root As Map = parser.NextObject";
_root = new anywheresoftware.b4a.objects.collections.Map();
_root = _parser.NextObject();
 //BA.debugLineNum = 167;BA.debugLine="Dim device As Map = root.Get(\"device\")";
_device = new anywheresoftware.b4a.objects.collections.Map();
_device = (anywheresoftware.b4a.objects.collections.Map) anywheresoftware.b4a.AbsObjectWrapper.ConvertToWrapper(new anywheresoftware.b4a.objects.collections.Map(), (java.util.Map)(_root.Get((Object)("device"))));
 //BA.debugLineNum = 168;BA.debugLine="Log(device.Get(\"id\"))";
anywheresoftware.b4a.keywords.Common.LogImpl("2589833",BA.ObjectToString(_device.Get((Object)("id"))),0);
 //BA.debugLineNum = 169;BA.debugLine="Log(device.Get(\"name\"))";
anywheresoftware.b4a.keywords.Common.LogImpl("2589834",BA.ObjectToString(_device.Get((Object)("name"))),0);
 //BA.debugLineNum = 170;BA.debugLine="Log(device.Get(\"status\"))";
anywheresoftware.b4a.keywords.Common.LogImpl("2589835",BA.ObjectToString(_device.Get((Object)("status"))),0);
 //BA.debugLineNum = 171;BA.debugLine="Log(device.Get(\"last_connection_at\"))";
anywheresoftware.b4a.keywords.Common.LogImpl("2589836",BA.ObjectToString(_device.Get((Object)("last_connection_at"))),0);
 //BA.debugLineNum = 173;BA.debugLine="If device.Get(\"name\") = ServarName Then";
if ((_device.Get((Object)("name"))).equals((Object)(mostCurrent._servarname))) { 
 //BA.debugLineNum = 174;BA.debugLine="firstCheck = 2";
_firstcheck = (byte) (2);
 //BA.debugLineNum = 175;BA.debugLine="lblServer.Text = \"Dta read\"";
mostCurrent._lblserver.setText(BA.ObjectToCharSequence("Dta read"));
 };
 //BA.debugLineNum = 177;BA.debugLine="timeRead = 0";
_timeread = (byte) (0);
 //BA.debugLineNum = 179;BA.debugLine="Dim modules As List = root.Get(\"modules\")";
_modules = new anywheresoftware.b4a.objects.collections.List();
_modules = (anywheresoftware.b4a.objects.collections.List) anywheresoftware.b4a.AbsObjectWrapper.ConvertToWrapper(new anywheresoftware.b4a.objects.collections.List(), (java.util.List)(_root.Get((Object)("modules"))));
 //BA.debugLineNum = 181;BA.debugLine="For Each m As Map In modules";
_m = new anywheresoftware.b4a.objects.collections.Map();
{
final anywheresoftware.b4a.BA.IterableList group16 = _modules;
final int groupLen16 = group16.getSize()
;int index16 = 0;
;
for (; index16 < groupLen16;index16++){
_m = (anywheresoftware.b4a.objects.collections.Map) anywheresoftware.b4a.AbsObjectWrapper.ConvertToWrapper(new anywheresoftware.b4a.objects.collections.Map(), (java.util.Map)(group16.Get(index16)));
 //BA.debugLineNum = 183;BA.debugLine="Log(\"------ Module ------\")";
anywheresoftware.b4a.keywords.Common.LogImpl("2589848","------ Module ------",0);
 //BA.debugLineNum = 184;BA.debugLine="Log(\"ID: \" & m.Get(\"id\"))";
anywheresoftware.b4a.keywords.Common.LogImpl("2589849","ID: "+BA.ObjectToString(_m.Get((Object)("id"))),0);
 //BA.debugLineNum = 185;BA.debugLine="Log(\"Name: \" & m.Get(\"name\"))";
anywheresoftware.b4a.keywords.Common.LogImpl("2589850","Name: "+BA.ObjectToString(_m.Get((Object)("name"))),0);
 //BA.debugLineNum = 186;BA.debugLine="Log(\"Type: \" & m.Get(\"type\"))";
anywheresoftware.b4a.keywords.Common.LogImpl("2589851","Type: "+BA.ObjectToString(_m.Get((Object)("type"))),0);
 //BA.debugLineNum = 187;BA.debugLine="Log(\"Active: \" & m.Get(\"active\"))";
anywheresoftware.b4a.keywords.Common.LogImpl("2589852","Active: "+BA.ObjectToString(_m.Get((Object)("active"))),0);
 //BA.debugLineNum = 189;BA.debugLine="If firstCheck = 2 Then";
if (_firstcheck==2) { 
 //BA.debugLineNum = 192;BA.debugLine="If m.Get(\"slug\") = \"1\" Then";
if ((_m.Get((Object)("slug"))).equals((Object)("1"))) { 
 //BA.debugLineNum = 193;BA.debugLine="Label9.Text = m.Get(\"name\")";
mostCurrent._label9.setText(BA.ObjectToCharSequence(_m.Get((Object)("name"))));
 //BA.debugLineNum = 196;BA.debugLine="If m.Get(\"active\") = 1 Then";
if ((_m.Get((Object)("active"))).equals((Object)(1))) { 
 //BA.debugLineNum = 197;BA.debugLine="bmp.Initialize(LoadBitmap(File.DirAssets, \"o";
mostCurrent._bmp.Initialize((android.graphics.Bitmap)(anywheresoftware.b4a.keywords.Common.LoadBitmap(anywheresoftware.b4a.keywords.Common.File.getDirAssets(),"on_button.png").getObject()));
 //BA.debugLineNum = 198;BA.debugLine="Button1.Background = bmp";
mostCurrent._button1.setBackground((android.graphics.drawable.Drawable)(mostCurrent._bmp.getObject()));
 //BA.debugLineNum = 199;BA.debugLine="out1State = 1";
_out1state = (byte) (1);
 };
 //BA.debugLineNum = 202;BA.debugLine="If m.Get(\"active\") = 0 Then";
if ((_m.Get((Object)("active"))).equals((Object)(0))) { 
 //BA.debugLineNum = 203;BA.debugLine="bmp.Initialize(LoadBitmap(File.DirAssets, \"o";
mostCurrent._bmp.Initialize((android.graphics.Bitmap)(anywheresoftware.b4a.keywords.Common.LoadBitmap(anywheresoftware.b4a.keywords.Common.File.getDirAssets(),"off_button.png").getObject()));
 //BA.debugLineNum = 204;BA.debugLine="Button1.Background = bmp";
mostCurrent._button1.setBackground((android.graphics.drawable.Drawable)(mostCurrent._bmp.getObject()));
 //BA.debugLineNum = 205;BA.debugLine="out1State = 0";
_out1state = (byte) (0);
 };
 };
 };
 //BA.debugLineNum = 214;BA.debugLine="If m.ContainsKey(\"data\") Then";
if (_m.ContainsKey((Object)("data"))) { 
 //BA.debugLineNum = 215;BA.debugLine="Dim dataStr As Object = m.Get(\"data\")";
_datastr = _m.Get((Object)("data"));
 //BA.debugLineNum = 217;BA.debugLine="If dataStr = Null Or dataStr = \"\" Then";
if (_datastr== null || (_datastr).equals((Object)(""))) { 
 //BA.debugLineNum = 218;BA.debugLine="Log(\"Data = null\")";
anywheresoftware.b4a.keywords.Common.LogImpl("2589883","Data = null",0);
 }else {
 //BA.debugLineNum = 221;BA.debugLine="Try";
try { //BA.debugLineNum = 222;BA.debugLine="Dim p2 As JSONParser";
_p2 = new anywheresoftware.b4a.objects.collections.JSONParser();
 //BA.debugLineNum = 223;BA.debugLine="p2.Initialize(dataStr)";
_p2.Initialize(BA.ObjectToString(_datastr));
 //BA.debugLineNum = 224;BA.debugLine="Dim dataMap As Map = p2.NextObject";
_datamap = new anywheresoftware.b4a.objects.collections.Map();
_datamap = _p2.NextObject();
 //BA.debugLineNum = 226;BA.debugLine="Dim temp As String = dataMap.Get(\"temp\")";
_temp = BA.ObjectToString(_datamap.Get((Object)("temp")));
 //BA.debugLineNum = 227;BA.debugLine="Log(\"Temp: \" & temp)";
anywheresoftware.b4a.keywords.Common.LogImpl("2589892","Temp: "+_temp,0);
 } 
       catch (Exception e49) {
			processBA.setLastException(e49); //BA.debugLineNum = 229;BA.debugLine="Log(\"inner json parse error\")";
anywheresoftware.b4a.keywords.Common.LogImpl("2589894","inner json parse error",0);
 };
 };
 }else {
 //BA.debugLineNum = 233;BA.debugLine="Log(\"Data key not found\")";
anywheresoftware.b4a.keywords.Common.LogImpl("2589898","Data key not found",0);
 };
 }
};
 } 
       catch (Exception e57) {
			processBA.setLastException(e57); //BA.debugLineNum = 239;BA.debugLine="Log(\"Main JSON parse error\")";
anywheresoftware.b4a.keywords.Common.LogImpl("2589904","Main JSON parse error",0);
 };
 //BA.debugLineNum = 241;BA.debugLine="End Sub";
return "";
}

public static void initializeProcessGlobals() {
    
    if (main.processGlobalsRun == false) {
	    main.processGlobalsRun = true;
		try {
		        main._process_globals();
starter._process_globals();
setting._process_globals();
		
        } catch (Exception e) {
			throw new RuntimeException(e);
		}
    }
}public static String  _process_globals() throws Exception{
 //BA.debugLineNum = 15;BA.debugLine="Sub Process_Globals";
 //BA.debugLineNum = 17;BA.debugLine="Dim udp As UDPSocket";
_udp = new anywheresoftware.b4a.objects.SocketWrapper.UDPSocket();
 //BA.debugLineNum = 18;BA.debugLine="Dim masterIP As String = \"192.168.4.1\"";
_masterip = "192.168.4.1";
 //BA.debugLineNum = 19;BA.debugLine="Dim masterPort As Int = 4210";
_masterport = (int) (4210);
 //BA.debugLineNum = 20;BA.debugLine="Dim Timer1 As Timer";
_timer1 = new anywheresoftware.b4a.objects.Timer();
 //BA.debugLineNum = 21;BA.debugLine="End Sub";
return "";
}
public static String  _sendcommandtomaster(String _cmd) throws Exception{
anywheresoftware.b4a.objects.collections.Map _map1 = null;
anywheresoftware.b4a.objects.collections.JSONParser.JSONGenerator _js = null;
String _json = "";
anywheresoftware.b4a.objects.SocketWrapper.UDPSocket.UDPPacket _packet = null;
 //BA.debugLineNum = 121;BA.debugLine="Sub SendCommandToMaster(cmd As String)";
 //BA.debugLineNum = 122;BA.debugLine="Dim map1 As Map";
_map1 = new anywheresoftware.b4a.objects.collections.Map();
 //BA.debugLineNum = 123;BA.debugLine="map1.Initialize";
_map1.Initialize();
 //BA.debugLineNum = 124;BA.debugLine="map1.Put(\"cmd\", cmd)";
_map1.Put((Object)("cmd"),(Object)(_cmd));
 //BA.debugLineNum = 126;BA.debugLine="Dim js As JSONGenerator";
_js = new anywheresoftware.b4a.objects.collections.JSONParser.JSONGenerator();
 //BA.debugLineNum = 127;BA.debugLine="js.Initialize(map1)";
_js.Initialize(_map1);
 //BA.debugLineNum = 128;BA.debugLine="Dim json As String";
_json = "";
 //BA.debugLineNum = 129;BA.debugLine="json = js.ToString";
_json = _js.ToString();
 //BA.debugLineNum = 132;BA.debugLine="Dim Packet As UDPPacket";
_packet = new anywheresoftware.b4a.objects.SocketWrapper.UDPSocket.UDPPacket();
 //BA.debugLineNum = 133;BA.debugLine="Packet.Initialize(json.GetBytes(\"UTF8\"), masterIP";
_packet.Initialize(_json.getBytes("UTF8"),_masterip,_masterport);
 //BA.debugLineNum = 134;BA.debugLine="udp.Send(Packet)";
_udp.Send(_packet);
 //BA.debugLineNum = 136;BA.debugLine="lblSlaves.Text = \"Sent: \" & cmd";
mostCurrent._lblslaves.setText(BA.ObjectToCharSequence("Sent: "+_cmd));
 //BA.debugLineNum = 137;BA.debugLine="End Sub";
return "";
}
public static String  _sendcommandtomaster2(String _cmd) throws Exception{
anywheresoftware.b4a.objects.SocketWrapper.UDPSocket.UDPPacket _packet = null;
 //BA.debugLineNum = 111;BA.debugLine="Sub SendCommandToMaster2(cmd As String)";
 //BA.debugLineNum = 113;BA.debugLine="Dim Packet As UDPPacket";
_packet = new anywheresoftware.b4a.objects.SocketWrapper.UDPSocket.UDPPacket();
 //BA.debugLineNum = 114;BA.debugLine="Packet.Initialize(cmd.GetBytes(\"UTF8\"), masterIP,";
_packet.Initialize(_cmd.getBytes("UTF8"),_masterip,_masterport);
 //BA.debugLineNum = 115;BA.debugLine="udp.Send(Packet)";
_udp.Send(_packet);
 //BA.debugLineNum = 117;BA.debugLine="lblSlaves.Text = \"Sent: \" & cmd";
mostCurrent._lblslaves.setText(BA.ObjectToCharSequence("Sent: "+_cmd));
 //BA.debugLineNum = 118;BA.debugLine="End Sub";
return "";
}
public static String  _timer1_tick() throws Exception{
 //BA.debugLineNum = 86;BA.debugLine="Sub timer1_Tick";
 //BA.debugLineNum = 88;BA.debugLine="If firstCheck = 0  Then";
if (_firstcheck==0) { 
 //BA.debugLineNum = 89;BA.debugLine="checkTime = checkTime + 1";
_checktime = (byte) (_checktime+1);
 //BA.debugLineNum = 90;BA.debugLine="Label17.Text = checkTime";
mostCurrent._label17.setText(BA.ObjectToCharSequence(_checktime));
 //BA.debugLineNum = 91;BA.debugLine="SendCommandToMaster2(\"Android check\")";
_sendcommandtomaster2("Android check");
 };
 //BA.debugLineNum = 94;BA.debugLine="If firstCheck = 1  Then";
if (_firstcheck==1) { 
 //BA.debugLineNum = 95;BA.debugLine="checkTime = checkTime + 1";
_checktime = (byte) (_checktime+1);
 //BA.debugLineNum = 96;BA.debugLine="Label17.Text = checkTime";
mostCurrent._label17.setText(BA.ObjectToCharSequence(_checktime));
 //BA.debugLineNum = 97;BA.debugLine="SendCommandToMaster2(\"Android Get Data\")";
_sendcommandtomaster2("Android Get Data");
 };
 //BA.debugLineNum = 100;BA.debugLine="If firstCheck = 2  Then";
if (_firstcheck==2) { 
 //BA.debugLineNum = 101;BA.debugLine="timeRead = timeRead + 1";
_timeread = (byte) (_timeread+1);
 //BA.debugLineNum = 102;BA.debugLine="If timeRead >= 2 Then";
if (_timeread>=2) { 
 //BA.debugLineNum = 103;BA.debugLine="checkTime = checkTime + 1";
_checktime = (byte) (_checktime+1);
 //BA.debugLineNum = 104;BA.debugLine="Label17.Text = checkTime";
mostCurrent._label17.setText(BA.ObjectToCharSequence(_checktime));
 //BA.debugLineNum = 105;BA.debugLine="SendCommandToMaster2(\"Android Get Data\")";
_sendcommandtomaster2("Android Get Data");
 };
 };
 //BA.debugLineNum = 109;BA.debugLine="End Sub";
return "";
}
public static String  _udp_packetarrived(anywheresoftware.b4a.objects.SocketWrapper.UDPSocket.UDPPacket _packet) throws Exception{
String _msg = "";
String _inputdata = "";
 //BA.debugLineNum = 140;BA.debugLine="Sub UDP_PacketArrived(Packet As UDPPacket)";
 //BA.debugLineNum = 141;BA.debugLine="Dim msg As String";
_msg = "";
 //BA.debugLineNum = 142;BA.debugLine="msg = BytesToString(Packet.Data, 0, Packet.Data.L";
_msg = anywheresoftware.b4a.keywords.Common.BytesToString(_packet.getData(),(int) (0),_packet.getData().length,"UTF8");
 //BA.debugLineNum = 143;BA.debugLine="lblServer.Text =  msg";
mostCurrent._lblserver.setText(BA.ObjectToCharSequence(_msg));
 //BA.debugLineNum = 145;BA.debugLine="Dim inputData As String";
_inputdata = "";
 //BA.debugLineNum = 146;BA.debugLine="inputData = msg.Trim";
_inputdata = _msg.trim();
 //BA.debugLineNum = 147;BA.debugLine="If inputData = \"OK\" Then";
if ((_inputdata).equals("OK")) { 
 //BA.debugLineNum = 148;BA.debugLine="firstCheck = 1";
_firstcheck = (byte) (1);
 //BA.debugLineNum = 149;BA.debugLine="checkTime = 0";
_checktime = (byte) (0);
 //BA.debugLineNum = 150;BA.debugLine="lblServer.Text = \"master ok\"";
mostCurrent._lblserver.setText(BA.ObjectToCharSequence("master ok"));
 //BA.debugLineNum = 151;BA.debugLine="SendCommandToMaster2(\"Android Get Data\")";
_sendcommandtomaster2("Android Get Data");
 };
 //BA.debugLineNum = 154;BA.debugLine="Log(inputData)";
anywheresoftware.b4a.keywords.Common.LogImpl("2524302",_inputdata,0);
 //BA.debugLineNum = 155;BA.debugLine="ParseJson(inputData)";
_parsejson(_inputdata);
 //BA.debugLineNum = 157;BA.debugLine="End Sub";
return "";
}
}
