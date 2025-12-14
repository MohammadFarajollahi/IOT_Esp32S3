B4A=true
Group=Default Group
ModulesStructureVersion=1
Type=Activity
Version=13.1
@EndOfDesignText@
#Region  Activity Attributes 
	#FullScreen: False
	#IncludeTitle: false
#End Region

Sub Process_Globals

End Sub


Sub Globals
	'These global variables will be redeclared each time the activity is created.
	'These variables can only be accessed from this module.

	Private EditText1 As EditText
	Private EditText2 As EditText
	Private Button1 As Button
	Private Button2 As Button
	Private ListView1 As ListView
	Private Label4 As Label
	Private Button3 As Button
End Sub

Sub Activity_Create(FirstTime As Boolean)
	'Do not forget to load the layout file created with the visual designer. For example:
	Activity.LoadLayout("Setting")
End Sub

Sub Activity_Resume
'	rp.CheckAndRequest(rp.PERMISSION_ACCESS_FINE_LOCATION)
'	rp.CheckAndRequest("android.permission.BLUETOOTH_CONNECT")
End Sub

Sub Activity_Pause (UserClosed As Boolean)
	
End Sub