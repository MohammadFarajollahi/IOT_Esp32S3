package IOT.example;


import anywheresoftware.b4a.BA;
import anywheresoftware.b4a.B4AClass;
import anywheresoftware.b4a.BALayout;
import anywheresoftware.b4a.debug.*;

public class httpjob extends B4AClass.ImplB4AClass implements BA.SubDelegator{
    private static java.util.HashMap<String, java.lang.reflect.Method> htSubs;
    private void innerInitialize(BA _ba) throws Exception {
        if (ba == null) {
            ba = new BA(_ba, this, htSubs, "IOT.example.httpjob");
            if (htSubs == null) {
                ba.loadHtSubs(this.getClass());
                htSubs = ba.htSubs;
            }
            
        }
        if (BA.isShellModeRuntimeCheck(ba)) 
			   this.getClass().getMethod("_class_globals", IOT.example.httpjob.class).invoke(this, new Object[] {null});
        else
            ba.raiseEvent2(null, true, "class_globals", false);
    }

 public anywheresoftware.b4a.keywords.Common __c = null;
public String _vvvv7 = "";
public boolean _vvvv0 = false;
public String _vvvvv1 = "";
public String _vvvvv2 = "";
public String _vvvvv3 = "";
public Object _vvvvv4 = null;
public String _vvvvv5 = "";
public anywheresoftware.b4h.okhttp.OkHttpClientWrapper.OkHttpRequest _vvvvv6 = null;
public anywheresoftware.b4h.okhttp.OkHttpClientWrapper.OkHttpResponse _vvvvv7 = null;
public Object _vvvvv0 = null;
public String _vvvvvv1 = "";
public String _vvvvvv2 = "";
public IOT.example.main _vvvvvv3 = null;
public IOT.example.starter _vvvvvv4 = null;
public IOT.example.httputils2service _vvvvvv5 = null;
public static class _multipartfiledata{
public boolean IsInitialized;
public String Dir;
public String FileName;
public String KeyName;
public String ContentType;
public void Initialize() {
IsInitialized = true;
Dir = "";
FileName = "";
KeyName = "";
ContentType = "";
}
@Override
		public String toString() {
			return BA.TypeToString(this, false);
		}}
public String  _v6(String _link) throws Exception{
 //BA.debugLineNum = 52;BA.debugLine="Private Sub AddScheme (Link As String) As String";
 //BA.debugLineNum = 53;BA.debugLine="If DefaultScheme = \"\" Or Link.Contains(\":\") Then";
if ((_vvvvvv2).equals("") || _link.contains(":")) { 
if (true) return _link;};
 //BA.debugLineNum = 54;BA.debugLine="Return DefaultScheme & \"://\" & Link";
if (true) return _vvvvvv2+"://"+_link;
 //BA.debugLineNum = 55;BA.debugLine="End Sub";
return "";
}
public String  _class_globals() throws Exception{
 //BA.debugLineNum = 2;BA.debugLine="Sub Class_Globals";
 //BA.debugLineNum = 3;BA.debugLine="Public JobName As String";
_vvvv7 = "";
 //BA.debugLineNum = 4;BA.debugLine="Public Success As Boolean";
_vvvv0 = false;
 //BA.debugLineNum = 5;BA.debugLine="Public Username, Password As String";
_vvvvv1 = "";
_vvvvv2 = "";
 //BA.debugLineNum = 6;BA.debugLine="Public ErrorMessage As String";
_vvvvv3 = "";
 //BA.debugLineNum = 7;BA.debugLine="Private target As Object";
_vvvvv4 = new Object();
 //BA.debugLineNum = 13;BA.debugLine="Private taskId As String";
_vvvvv5 = "";
 //BA.debugLineNum = 15;BA.debugLine="Private req As OkHttpRequest";
_vvvvv6 = new anywheresoftware.b4h.okhttp.OkHttpClientWrapper.OkHttpRequest();
 //BA.debugLineNum = 16;BA.debugLine="Public Response As OkHttpResponse";
_vvvvv7 = new anywheresoftware.b4h.okhttp.OkHttpClientWrapper.OkHttpResponse();
 //BA.debugLineNum = 25;BA.debugLine="Public Tag As Object";
_vvvvv0 = new Object();
 //BA.debugLineNum = 26;BA.debugLine="Type MultipartFileData (Dir As String, FileName A";
;
 //BA.debugLineNum = 30;BA.debugLine="Private Const InvalidURL As String = \"https://inv";
_vvvvvv1 = "https://invalid-url/";
 //BA.debugLineNum = 31;BA.debugLine="Public DefaultScheme As String = \"https\"";
_vvvvvv2 = "https";
 //BA.debugLineNum = 32;BA.debugLine="End Sub";
return "";
}
public String  _v7(int _id) throws Exception{
 //BA.debugLineNum = 315;BA.debugLine="Public Sub Complete (id As Int)";
 //BA.debugLineNum = 316;BA.debugLine="taskId = id";
_vvvvv5 = BA.NumberToString(_id);
 //BA.debugLineNum = 317;BA.debugLine="CallSubDelayed2(target, \"JobDone\", Me)";
__c.CallSubDelayed2(ba,_vvvvv4,"JobDone",this);
 //BA.debugLineNum = 318;BA.debugLine="End Sub";
return "";
}
public String  _v0(String _link) throws Exception{
 //BA.debugLineNum = 261;BA.debugLine="Public Sub Delete(Link As String)";
 //BA.debugLineNum = 262;BA.debugLine="Try";
try { //BA.debugLineNum = 263;BA.debugLine="Link = AddScheme(Link)";
_link = _v6(_link);
 //BA.debugLineNum = 264;BA.debugLine="req.InitializeDelete(Link)";
_vvvvv6.InitializeDelete(_link);
 } 
       catch (Exception e5) {
			ba.setLastException(e5); //BA.debugLineNum = 266;BA.debugLine="Log($\"Invalid link: ${Link}\"$)";
__c.LogImpl("92686981",("Invalid link: "+__c.SmartStringFormatter("",(Object)(_link))+""),0);
 //BA.debugLineNum = 267;BA.debugLine="req.InitializeDelete(InvalidURL)";
_vvvvv6.InitializeDelete(_vvvvvv1);
 };
 //BA.debugLineNum = 269;BA.debugLine="CallSubDelayed2(HttpUtils2Service, \"SubmitJob\", M";
__c.CallSubDelayed2(ba,(Object)(_vvvvvv5.getObject()),"SubmitJob",this);
 //BA.debugLineNum = 270;BA.debugLine="End Sub";
return "";
}
public String  _vv1(String _link,String[] _parameters) throws Exception{
 //BA.debugLineNum = 272;BA.debugLine="Public Sub Delete2(Link As String, Parameters() As";
 //BA.debugLineNum = 273;BA.debugLine="Try";
try { //BA.debugLineNum = 274;BA.debugLine="Link = AddScheme(Link)";
_link = _v6(_link);
 //BA.debugLineNum = 275;BA.debugLine="req.InitializeDelete(escapeLink(Link, Parameters";
_vvvvv6.InitializeDelete(_vv4(_link,_parameters));
 } 
       catch (Exception e5) {
			ba.setLastException(e5); //BA.debugLineNum = 277;BA.debugLine="Log($\"Invalid link: ${Link}\"$)";
__c.LogImpl("92752517",("Invalid link: "+__c.SmartStringFormatter("",(Object)(_link))+""),0);
 //BA.debugLineNum = 278;BA.debugLine="req.InitializeDelete(escapeLink(InvalidURL, Para";
_vvvvv6.InitializeDelete(_vv4(_vvvvvv1,_parameters));
 };
 //BA.debugLineNum = 280;BA.debugLine="CallSubDelayed2(HttpUtils2Service, \"SubmitJob\", M";
__c.CallSubDelayed2(ba,(Object)(_vvvvvv5.getObject()),"SubmitJob",this);
 //BA.debugLineNum = 281;BA.debugLine="End Sub";
return "";
}
public String  _vv2(String _link) throws Exception{
 //BA.debugLineNum = 219;BA.debugLine="Public Sub Download(Link As String)";
 //BA.debugLineNum = 220;BA.debugLine="Try";
try { //BA.debugLineNum = 221;BA.debugLine="Link = AddScheme(Link)";
_link = _v6(_link);
 //BA.debugLineNum = 222;BA.debugLine="req.InitializeGet(Link)";
_vvvvv6.InitializeGet(_link);
 } 
       catch (Exception e5) {
			ba.setLastException(e5); //BA.debugLineNum = 224;BA.debugLine="Log($\"Invalid link: ${Link}\"$)";
__c.LogImpl("92490373",("Invalid link: "+__c.SmartStringFormatter("",(Object)(_link))+""),0);
 //BA.debugLineNum = 225;BA.debugLine="req.InitializeGet(InvalidURL)";
_vvvvv6.InitializeGet(_vvvvvv1);
 };
 //BA.debugLineNum = 227;BA.debugLine="CallSubDelayed2(HttpUtils2Service, \"SubmitJob\", M";
__c.CallSubDelayed2(ba,(Object)(_vvvvvv5.getObject()),"SubmitJob",this);
 //BA.debugLineNum = 228;BA.debugLine="End Sub";
return "";
}
public String  _vv3(String _link,String[] _parameters) throws Exception{
 //BA.debugLineNum = 235;BA.debugLine="Public Sub Download2(Link As String, Parameters()";
 //BA.debugLineNum = 236;BA.debugLine="Try";
try { //BA.debugLineNum = 237;BA.debugLine="Link = AddScheme(Link)";
_link = _v6(_link);
 //BA.debugLineNum = 238;BA.debugLine="req.InitializeGet(escapeLink(Link, Parameters))";
_vvvvv6.InitializeGet(_vv4(_link,_parameters));
 } 
       catch (Exception e5) {
			ba.setLastException(e5); //BA.debugLineNum = 240;BA.debugLine="Log($\"Invalid link: ${Link}\"$)";
__c.LogImpl("92555909",("Invalid link: "+__c.SmartStringFormatter("",(Object)(_link))+""),0);
 //BA.debugLineNum = 241;BA.debugLine="req.InitializeGet(escapeLink(InvalidURL, Paramet";
_vvvvv6.InitializeGet(_vv4(_vvvvvv1,_parameters));
 };
 //BA.debugLineNum = 243;BA.debugLine="CallSubDelayed2(HttpUtils2Service, \"SubmitJob\", M";
__c.CallSubDelayed2(ba,(Object)(_vvvvvv5.getObject()),"SubmitJob",this);
 //BA.debugLineNum = 244;BA.debugLine="End Sub";
return "";
}
public String  _vv4(String _link,String[] _parameters) throws Exception{
anywheresoftware.b4a.keywords.StringBuilderWrapper _sb = null;
anywheresoftware.b4a.objects.StringUtils _su = null;
int _i = 0;
 //BA.debugLineNum = 246;BA.debugLine="Private Sub escapeLink(Link As String, Parameters(";
 //BA.debugLineNum = 247;BA.debugLine="Dim sb As StringBuilder";
_sb = new anywheresoftware.b4a.keywords.StringBuilderWrapper();
 //BA.debugLineNum = 248;BA.debugLine="sb.Initialize";
_sb.Initialize();
 //BA.debugLineNum = 249;BA.debugLine="sb.Append(Link)";
_sb.Append(_link);
 //BA.debugLineNum = 250;BA.debugLine="If Parameters.Length > 0 Then sb.Append(\"?\")";
if (_parameters.length>0) { 
_sb.Append("?");};
 //BA.debugLineNum = 251;BA.debugLine="Dim su As StringUtils";
_su = new anywheresoftware.b4a.objects.StringUtils();
 //BA.debugLineNum = 252;BA.debugLine="For i = 0 To Parameters.Length - 1 Step 2";
{
final int step6 = 2;
final int limit6 = (int) (_parameters.length-1);
_i = (int) (0) ;
for (;_i <= limit6 ;_i = _i + step6 ) {
 //BA.debugLineNum = 253;BA.debugLine="If i > 0 Then sb.Append(\"&\")";
if (_i>0) { 
_sb.Append("&");};
 //BA.debugLineNum = 254;BA.debugLine="sb.Append(su.EncodeUrl(Parameters(i), \"UTF8\")).A";
_sb.Append(_su.EncodeUrl(_parameters[_i],"UTF8")).Append("=");
 //BA.debugLineNum = 255;BA.debugLine="sb.Append(su.EncodeUrl(Parameters(i + 1), \"UTF8\"";
_sb.Append(_su.EncodeUrl(_parameters[(int) (_i+1)],"UTF8"));
 }
};
 //BA.debugLineNum = 257;BA.debugLine="Return sb.ToString";
if (true) return _sb.ToString();
 //BA.debugLineNum = 258;BA.debugLine="End Sub";
return "";
}
public anywheresoftware.b4a.objects.drawable.CanvasWrapper.BitmapWrapper  _vv5() throws Exception{
anywheresoftware.b4a.objects.drawable.CanvasWrapper.BitmapWrapper _b = null;
 //BA.debugLineNum = 330;BA.debugLine="Public Sub GetBitmap As Bitmap";
 //BA.debugLineNum = 331;BA.debugLine="Dim b As Bitmap";
_b = new anywheresoftware.b4a.objects.drawable.CanvasWrapper.BitmapWrapper();
 //BA.debugLineNum = 332;BA.debugLine="b = LoadBitmap(HttpUtils2Service.TempFolder, task";
_b = __c.LoadBitmap(_vvvvvv5._v5 /*String*/ ,_vvvvv5);
 //BA.debugLineNum = 333;BA.debugLine="Return b";
if (true) return _b;
 //BA.debugLineNum = 334;BA.debugLine="End Sub";
return null;
}
public anywheresoftware.b4a.objects.drawable.CanvasWrapper.BitmapWrapper  _vv6(int _width,int _height,boolean _keepaspectratio) throws Exception{
 //BA.debugLineNum = 341;BA.debugLine="Public Sub GetBitmapResize(Width As Int, Height As";
 //BA.debugLineNum = 342;BA.debugLine="Return LoadBitmapResize(HttpUtils2Service.TempFol";
if (true) return __c.LoadBitmapResize(_vvvvvv5._v5 /*String*/ ,_vvvvv5,_width,_height,_keepaspectratio);
 //BA.debugLineNum = 343;BA.debugLine="End Sub";
return null;
}
public anywheresoftware.b4a.objects.drawable.CanvasWrapper.BitmapWrapper  _vv7(int _width,int _height) throws Exception{
 //BA.debugLineNum = 337;BA.debugLine="Public Sub GetBitmapSample(Width As Int, Height As";
 //BA.debugLineNum = 338;BA.debugLine="Return LoadBitmapSample(HttpUtils2Service.TempFol";
if (true) return __c.LoadBitmapSample(_vvvvvv5._v5 /*String*/ ,_vvvvv5,_width,_height);
 //BA.debugLineNum = 339;BA.debugLine="End Sub";
return null;
}
public anywheresoftware.b4a.objects.streams.File.InputStreamWrapper  _vv0() throws Exception{
anywheresoftware.b4a.objects.streams.File.InputStreamWrapper _in = null;
 //BA.debugLineNum = 347;BA.debugLine="Public Sub GetInputStream As InputStream";
 //BA.debugLineNum = 348;BA.debugLine="Dim In As InputStream";
_in = new anywheresoftware.b4a.objects.streams.File.InputStreamWrapper();
 //BA.debugLineNum = 349;BA.debugLine="In = File.OpenInput(HttpUtils2Service.TempFolder,";
_in = __c.File.OpenInput(_vvvvvv5._v5 /*String*/ ,_vvvvv5);
 //BA.debugLineNum = 350;BA.debugLine="Return In";
if (true) return _in;
 //BA.debugLineNum = 351;BA.debugLine="End Sub";
return null;
}
public anywheresoftware.b4h.okhttp.OkHttpClientWrapper.OkHttpRequest  _vvv1() throws Exception{
 //BA.debugLineNum = 310;BA.debugLine="Public Sub GetRequest As OkHttpRequest";
 //BA.debugLineNum = 311;BA.debugLine="Return req";
if (true) return _vvvvv6;
 //BA.debugLineNum = 312;BA.debugLine="End Sub";
return null;
}
public String  _vvv2() throws Exception{
 //BA.debugLineNum = 291;BA.debugLine="Public Sub GetString As String";
 //BA.debugLineNum = 292;BA.debugLine="Return GetString2(\"UTF8\")";
if (true) return _vvv3("UTF8");
 //BA.debugLineNum = 293;BA.debugLine="End Sub";
return "";
}
public String  _vvv3(String _encoding) throws Exception{
anywheresoftware.b4a.objects.streams.File.TextReaderWrapper _tr = null;
String _res = "";
 //BA.debugLineNum = 296;BA.debugLine="Public Sub GetString2(Encoding As String) As Strin";
 //BA.debugLineNum = 300;BA.debugLine="Dim tr As TextReader";
_tr = new anywheresoftware.b4a.objects.streams.File.TextReaderWrapper();
 //BA.debugLineNum = 301;BA.debugLine="tr.Initialize2(File.OpenInput(HttpUtils2Service.T";
_tr.Initialize2((java.io.InputStream)(__c.File.OpenInput(_vvvvvv5._v5 /*String*/ ,_vvvvv5).getObject()),_encoding);
 //BA.debugLineNum = 302;BA.debugLine="Dim res As String = tr.ReadAll";
_res = _tr.ReadAll();
 //BA.debugLineNum = 303;BA.debugLine="tr.Close";
_tr.Close();
 //BA.debugLineNum = 304;BA.debugLine="Return res";
if (true) return _res;
 //BA.debugLineNum = 306;BA.debugLine="End Sub";
return "";
}
public String  _vvv4(String _link) throws Exception{
 //BA.debugLineNum = 119;BA.debugLine="Public Sub Head(Link As String)";
 //BA.debugLineNum = 120;BA.debugLine="Try";
try { //BA.debugLineNum = 121;BA.debugLine="Link = AddScheme(Link)";
_link = _v6(_link);
 //BA.debugLineNum = 122;BA.debugLine="req.InitializeHead(Link)";
_vvvvv6.InitializeHead(_link);
 } 
       catch (Exception e5) {
			ba.setLastException(e5); //BA.debugLineNum = 124;BA.debugLine="Log($\"Invalid link: ${Link}\"$)";
__c.LogImpl("92228229",("Invalid link: "+__c.SmartStringFormatter("",(Object)(_link))+""),0);
 //BA.debugLineNum = 125;BA.debugLine="req.InitializeHead(InvalidURL)";
_vvvvv6.InitializeHead(_vvvvvv1);
 };
 //BA.debugLineNum = 127;BA.debugLine="CallSubDelayed2(HttpUtils2Service, \"SubmitJob\", M";
__c.CallSubDelayed2(ba,(Object)(_vvvvvv5.getObject()),"SubmitJob",this);
 //BA.debugLineNum = 128;BA.debugLine="End Sub";
return "";
}
public String  _initialize(anywheresoftware.b4a.BA _ba,String _name,Object _targetmodule) throws Exception{
innerInitialize(_ba);
anywheresoftware.b4j.object.JavaObject _jo = null;
 //BA.debugLineNum = 38;BA.debugLine="Public Sub Initialize (Name As String, TargetModul";
 //BA.debugLineNum = 39;BA.debugLine="JobName = Name";
_vvvv7 = _name;
 //BA.debugLineNum = 40;BA.debugLine="target = TargetModule";
_vvvvv4 = _targetmodule;
 //BA.debugLineNum = 42;BA.debugLine="If HttpUtils2Service.TempFolder = \"\" Then";
if ((_vvvvvv5._v5 /*String*/ ).equals("")) { 
 //BA.debugLineNum = 43;BA.debugLine="Dim jo As JavaObject";
_jo = new anywheresoftware.b4j.object.JavaObject();
 //BA.debugLineNum = 44;BA.debugLine="jo.InitializeNewInstance(Application.PackageName";
_jo.InitializeNewInstance(__c.Application.getPackageName()+".httputils2service",(Object[])(__c.Null));
 //BA.debugLineNum = 45;BA.debugLine="jo.RunMethod(\"onReceive\", Array(Null, Null))";
_jo.RunMethod("onReceive",new Object[]{__c.Null,__c.Null});
 };
 //BA.debugLineNum = 48;BA.debugLine="End Sub";
return "";
}
public boolean  _vvv5(anywheresoftware.b4a.objects.streams.File.OutputStreamWrapper _stream,boolean _empty) throws Exception{
 //BA.debugLineNum = 179;BA.debugLine="Private Sub MultipartStartSection (stream As Outpu";
 //BA.debugLineNum = 180;BA.debugLine="If empty = False Then";
if (_empty==__c.False) { 
 //BA.debugLineNum = 181;BA.debugLine="stream.WriteBytes(Array As Byte(13, 10), 0, 2)";
_stream.WriteBytes(new byte[]{(byte) (13),(byte) (10)},(int) (0),(int) (2));
 }else {
 //BA.debugLineNum = 183;BA.debugLine="empty = False";
_empty = __c.False;
 };
 //BA.debugLineNum = 185;BA.debugLine="Return empty";
if (true) return _empty;
 //BA.debugLineNum = 186;BA.debugLine="End Sub";
return false;
}
public String  _vvv6(String _link,byte[] _data) throws Exception{
 //BA.debugLineNum = 97;BA.debugLine="Public Sub PatchBytes(Link As String, Data() As By";
 //BA.debugLineNum = 98;BA.debugLine="Link = AddScheme(Link)";
_link = _v6(_link);
 //BA.debugLineNum = 106;BA.debugLine="Try";
try { //BA.debugLineNum = 107;BA.debugLine="req.InitializePatch2(Link, Data)";
_vvvvv6.InitializePatch2(_link,_data);
 } 
       catch (Exception e5) {
			ba.setLastException(e5); //BA.debugLineNum = 109;BA.debugLine="Log($\"Invalid link: ${Link}\"$)";
__c.LogImpl("92162700",("Invalid link: "+__c.SmartStringFormatter("",(Object)(_link))+""),0);
 //BA.debugLineNum = 110;BA.debugLine="req.InitializePatch2(InvalidURL, Data)";
_vvvvv6.InitializePatch2(_vvvvvv1,_data);
 };
 //BA.debugLineNum = 114;BA.debugLine="CallSubDelayed2(HttpUtils2Service, \"SubmitJob\", M";
__c.CallSubDelayed2(ba,(Object)(_vvvvvv5.getObject()),"SubmitJob",this);
 //BA.debugLineNum = 115;BA.debugLine="End Sub";
return "";
}
public String  _vvv7(String _link,String _text) throws Exception{
 //BA.debugLineNum = 92;BA.debugLine="Public Sub PatchString(Link As String, Text As Str";
 //BA.debugLineNum = 93;BA.debugLine="PatchBytes(Link, Text.GetBytes(\"UTF8\"))";
_vvv6(_link,_text.getBytes("UTF8"));
 //BA.debugLineNum = 94;BA.debugLine="End Sub";
return "";
}
public String  _vvv0(String _link,byte[] _data) throws Exception{
 //BA.debugLineNum = 63;BA.debugLine="Public Sub PostBytes(Link As String, Data() As Byt";
 //BA.debugLineNum = 64;BA.debugLine="Try";
try { //BA.debugLineNum = 65;BA.debugLine="Link = AddScheme(Link)";
_link = _v6(_link);
 //BA.debugLineNum = 66;BA.debugLine="req.InitializePost2(Link, Data)";
_vvvvv6.InitializePost2(_link,_data);
 } 
       catch (Exception e5) {
			ba.setLastException(e5); //BA.debugLineNum = 68;BA.debugLine="Log($\"Invalid link: ${Link}\"$)";
__c.LogImpl("91900549",("Invalid link: "+__c.SmartStringFormatter("",(Object)(_link))+""),0);
 //BA.debugLineNum = 69;BA.debugLine="req.InitializePost2(InvalidURL, Data)";
_vvvvv6.InitializePost2(_vvvvvv1,_data);
 };
 //BA.debugLineNum = 71;BA.debugLine="CallSubDelayed2(HttpUtils2Service, \"SubmitJob\", M";
__c.CallSubDelayed2(ba,(Object)(_vvvvvv5.getObject()),"SubmitJob",this);
 //BA.debugLineNum = 72;BA.debugLine="End Sub";
return "";
}
public String  _vvvv1(String _link,String _dir,String _filename) throws Exception{
int _length = 0;
anywheresoftware.b4a.objects.streams.File.InputStreamWrapper _in = null;
anywheresoftware.b4a.objects.streams.File.OutputStreamWrapper _out = null;
 //BA.debugLineNum = 190;BA.debugLine="Public Sub PostFile(Link As String, Dir As String,";
 //BA.debugLineNum = 191;BA.debugLine="Link = AddScheme(Link)";
_link = _v6(_link);
 //BA.debugLineNum = 196;BA.debugLine="Dim length As Int";
_length = 0;
 //BA.debugLineNum = 197;BA.debugLine="If Dir = File.DirAssets Then";
if ((_dir).equals(__c.File.getDirAssets())) { 
 //BA.debugLineNum = 198;BA.debugLine="Log(\"Cannot send files from the assets folder.\")";
__c.LogImpl("92424840","Cannot send files from the assets folder.",0);
 //BA.debugLineNum = 199;BA.debugLine="Return";
if (true) return "";
 };
 //BA.debugLineNum = 201;BA.debugLine="length = File.Size(Dir, FileName)";
_length = (int) (__c.File.Size(_dir,_filename));
 //BA.debugLineNum = 202;BA.debugLine="Dim In As InputStream";
_in = new anywheresoftware.b4a.objects.streams.File.InputStreamWrapper();
 //BA.debugLineNum = 203;BA.debugLine="In = File.OpenInput(Dir, FileName)";
_in = __c.File.OpenInput(_dir,_filename);
 //BA.debugLineNum = 204;BA.debugLine="If length < 1000000 Then '1mb";
if (_length<1000000) { 
 //BA.debugLineNum = 207;BA.debugLine="Dim out As OutputStream";
_out = new anywheresoftware.b4a.objects.streams.File.OutputStreamWrapper();
 //BA.debugLineNum = 208;BA.debugLine="out.InitializeToBytesArray(length)";
_out.InitializeToBytesArray(_length);
 //BA.debugLineNum = 209;BA.debugLine="File.Copy2(In, out)";
__c.File.Copy2((java.io.InputStream)(_in.getObject()),(java.io.OutputStream)(_out.getObject()));
 //BA.debugLineNum = 210;BA.debugLine="PostBytes(Link, out.ToBytesArray)";
_vvv0(_link,_out.ToBytesArray());
 }else {
 //BA.debugLineNum = 212;BA.debugLine="req.InitializePost(Link, In, length)";
_vvvvv6.InitializePost(_link,(java.io.InputStream)(_in.getObject()),_length);
 //BA.debugLineNum = 213;BA.debugLine="CallSubDelayed2(HttpUtils2Service, \"SubmitJob\",";
__c.CallSubDelayed2(ba,(Object)(_vvvvvv5.getObject()),"SubmitJob",this);
 };
 //BA.debugLineNum = 216;BA.debugLine="End Sub";
return "";
}
public String  _vvvv2(String _link,anywheresoftware.b4a.objects.collections.Map _namevalues,anywheresoftware.b4a.objects.collections.List _files) throws Exception{
String _boundary = "";
anywheresoftware.b4a.objects.streams.File.OutputStreamWrapper _stream = null;
byte[] _b = null;
String _eol = "";
boolean _empty = false;
String _key = "";
String _value = "";
String _s = "";
IOT.example.httpjob._multipartfiledata _fd = null;
anywheresoftware.b4a.objects.streams.File.InputStreamWrapper _in = null;
 //BA.debugLineNum = 133;BA.debugLine="Public Sub PostMultipart(Link As String, NameValue";
 //BA.debugLineNum = 134;BA.debugLine="Dim boundary As String = \"-----------------------";
_boundary = "---------------------------1461124740692";
 //BA.debugLineNum = 135;BA.debugLine="Dim stream As OutputStream";
_stream = new anywheresoftware.b4a.objects.streams.File.OutputStreamWrapper();
 //BA.debugLineNum = 136;BA.debugLine="stream.InitializeToBytesArray(0)";
_stream.InitializeToBytesArray((int) (0));
 //BA.debugLineNum = 137;BA.debugLine="Dim b() As Byte";
_b = new byte[(int) (0)];
;
 //BA.debugLineNum = 138;BA.debugLine="Dim eol As String = Chr(13) & Chr(10)";
_eol = BA.ObjectToString(__c.Chr((int) (13)))+BA.ObjectToString(__c.Chr((int) (10)));
 //BA.debugLineNum = 139;BA.debugLine="Dim empty As Boolean = True";
_empty = __c.True;
 //BA.debugLineNum = 140;BA.debugLine="If NameValues <> Null And NameValues.IsInitialize";
if (_namevalues!= null && _namevalues.IsInitialized()) { 
 //BA.debugLineNum = 141;BA.debugLine="For Each key As String In NameValues.Keys";
{
final anywheresoftware.b4a.BA.IterableList group8 = _namevalues.Keys();
final int groupLen8 = group8.getSize()
;int index8 = 0;
;
for (; index8 < groupLen8;index8++){
_key = BA.ObjectToString(group8.Get(index8));
 //BA.debugLineNum = 142;BA.debugLine="Dim value As String = NameValues.Get(key)";
_value = BA.ObjectToString(_namevalues.Get((Object)(_key)));
 //BA.debugLineNum = 143;BA.debugLine="empty = MultipartStartSection (stream, empty)";
_empty = _vvv5(_stream,_empty);
 //BA.debugLineNum = 144;BA.debugLine="Dim s As String = _ $\"--${boundary} Content-Dis";
_s = ("--"+__c.SmartStringFormatter("",(Object)(_boundary))+"\n"+"Content-Disposition: form-data; name=\""+__c.SmartStringFormatter("",(Object)(_key))+"\"\n"+"\n"+""+__c.SmartStringFormatter("",(Object)(_value))+"");
 //BA.debugLineNum = 149;BA.debugLine="b = s.Replace(CRLF, eol).GetBytes(\"UTF8\")";
_b = _s.replace(__c.CRLF,_eol).getBytes("UTF8");
 //BA.debugLineNum = 150;BA.debugLine="stream.WriteBytes(b, 0, b.Length)";
_stream.WriteBytes(_b,(int) (0),_b.length);
 }
};
 };
 //BA.debugLineNum = 153;BA.debugLine="If Files <> Null And Files.IsInitialized Then";
if (_files!= null && _files.IsInitialized()) { 
 //BA.debugLineNum = 154;BA.debugLine="For Each fd As MultipartFileData In Files";
{
final anywheresoftware.b4a.BA.IterableList group17 = _files;
final int groupLen17 = group17.getSize()
;int index17 = 0;
;
for (; index17 < groupLen17;index17++){
_fd = (IOT.example.httpjob._multipartfiledata)(group17.Get(index17));
 //BA.debugLineNum = 155;BA.debugLine="empty = MultipartStartSection (stream, empty)";
_empty = _vvv5(_stream,_empty);
 //BA.debugLineNum = 156;BA.debugLine="Dim s As String = _ $\"--${boundary} Content-Dis";
_s = ("--"+__c.SmartStringFormatter("",(Object)(_boundary))+"\n"+"Content-Disposition: form-data; name=\""+__c.SmartStringFormatter("",(Object)(_fd.KeyName /*String*/ ))+"\"; filename=\""+__c.SmartStringFormatter("",(Object)(_fd.FileName /*String*/ ))+"\"\n"+"Content-Type: "+__c.SmartStringFormatter("",(Object)(_fd.ContentType /*String*/ ))+"\n"+"\n"+"");
 //BA.debugLineNum = 162;BA.debugLine="b = s.Replace(CRLF, eol).GetBytes(\"UTF8\")";
_b = _s.replace(__c.CRLF,_eol).getBytes("UTF8");
 //BA.debugLineNum = 163;BA.debugLine="stream.WriteBytes(b, 0, b.Length)";
_stream.WriteBytes(_b,(int) (0),_b.length);
 //BA.debugLineNum = 164;BA.debugLine="Dim in As InputStream = File.OpenInput(fd.Dir,";
_in = new anywheresoftware.b4a.objects.streams.File.InputStreamWrapper();
_in = __c.File.OpenInput(_fd.Dir /*String*/ ,_fd.FileName /*String*/ );
 //BA.debugLineNum = 165;BA.debugLine="File.Copy2(in, stream)";
__c.File.Copy2((java.io.InputStream)(_in.getObject()),(java.io.OutputStream)(_stream.getObject()));
 }
};
 };
 //BA.debugLineNum = 168;BA.debugLine="empty = MultipartStartSection (stream, empty)";
_empty = _vvv5(_stream,_empty);
 //BA.debugLineNum = 169;BA.debugLine="s = _ $\"--${boundary}-- \"$";
_s = ("--"+__c.SmartStringFormatter("",(Object)(_boundary))+"--\n"+"");
 //BA.debugLineNum = 172;BA.debugLine="b = s.Replace(CRLF, eol).GetBytes(\"UTF8\")";
_b = _s.replace(__c.CRLF,_eol).getBytes("UTF8");
 //BA.debugLineNum = 173;BA.debugLine="stream.WriteBytes(b, 0, b.Length)";
_stream.WriteBytes(_b,(int) (0),_b.length);
 //BA.debugLineNum = 174;BA.debugLine="PostBytes(Link, stream.ToBytesArray)";
_vvv0(_link,_stream.ToBytesArray());
 //BA.debugLineNum = 175;BA.debugLine="req.SetContentType(\"multipart/form-data; boundary";
_vvvvv6.SetContentType("multipart/form-data; boundary="+_boundary);
 //BA.debugLineNum = 176;BA.debugLine="req.SetContentEncoding(\"UTF8\")";
_vvvvv6.SetContentEncoding("UTF8");
 //BA.debugLineNum = 177;BA.debugLine="End Sub";
return "";
}
public String  _vvvv3(String _link,String _text) throws Exception{
 //BA.debugLineNum = 58;BA.debugLine="Public Sub PostString(Link As String, Text As Stri";
 //BA.debugLineNum = 59;BA.debugLine="PostBytes(Link, Text.GetBytes(\"UTF8\"))";
_vvv0(_link,_text.getBytes("UTF8"));
 //BA.debugLineNum = 60;BA.debugLine="End Sub";
return "";
}
public String  _vvvv4(String _link,byte[] _data) throws Exception{
 //BA.debugLineNum = 80;BA.debugLine="Public Sub PutBytes(Link As String, Data() As Byte";
 //BA.debugLineNum = 81;BA.debugLine="Try";
try { //BA.debugLineNum = 82;BA.debugLine="Link = AddScheme(Link)";
_link = _v6(_link);
 //BA.debugLineNum = 83;BA.debugLine="req.InitializePut2(Link, Data)";
_vvvvv6.InitializePut2(_link,_data);
 } 
       catch (Exception e5) {
			ba.setLastException(e5); //BA.debugLineNum = 85;BA.debugLine="Log($\"Invalid link: ${Link}\"$)";
__c.LogImpl("92031621",("Invalid link: "+__c.SmartStringFormatter("",(Object)(_link))+""),0);
 //BA.debugLineNum = 86;BA.debugLine="req.InitializePut2(InvalidURL, Data)";
_vvvvv6.InitializePut2(_vvvvvv1,_data);
 };
 //BA.debugLineNum = 88;BA.debugLine="CallSubDelayed2(HttpUtils2Service, \"SubmitJob\", M";
__c.CallSubDelayed2(ba,(Object)(_vvvvvv5.getObject()),"SubmitJob",this);
 //BA.debugLineNum = 89;BA.debugLine="End Sub";
return "";
}
public String  _vvvv5(String _link,String _text) throws Exception{
 //BA.debugLineNum = 75;BA.debugLine="Public Sub PutString(Link As String, Text As Strin";
 //BA.debugLineNum = 76;BA.debugLine="PutBytes(Link, Text.GetBytes(\"UTF8\"))";
_vvvv4(_link,_text.getBytes("UTF8"));
 //BA.debugLineNum = 77;BA.debugLine="End Sub";
return "";
}
public String  _vvvv6() throws Exception{
 //BA.debugLineNum = 284;BA.debugLine="Public Sub Release";
 //BA.debugLineNum = 286;BA.debugLine="File.Delete(HttpUtils2Service.TempFolder, taskId)";
__c.File.Delete(_vvvvvv5._v5 /*String*/ ,_vvvvv5);
 //BA.debugLineNum = 288;BA.debugLine="End Sub";
return "";
}
public Object callSub(String sub, Object sender, Object[] args) throws Exception {
BA.senderHolder.set(sender);
return BA.SubDelegator.SubNotFound;
}
}
