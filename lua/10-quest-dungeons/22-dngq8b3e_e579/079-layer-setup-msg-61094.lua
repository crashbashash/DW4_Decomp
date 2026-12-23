-- start.lua
-- Sets up the stage once its files are loaded: lights, players, doors, barriers, buttons, laser guns, healing place
-- and return gate. By flags 188 to 249 it leaves out finished box groups and destroyed objects and restores opened
-- doors and pressed buttons. Doors that shut only when a fight begins are opened here each time.
local local_0
-- The message that the boss is defeated, kept in a global for a later script.
mswk61094 = "TALKFONT01/font00/I<10>"
funcStartLayerSet()
-- Light colours of this stage, set only if the light setting in the options is not 0.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<0.9,1.0,0.9>/V<1.0,0.9,1.0>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.25,0.18,0.25>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
-- The 23 doors, all closed at first. The last word is the sign on the door: beat the enemies (CLEAR), find the button
-- (BUTTON), the boss is behind it (BOSS).
be:sd("MODELCTRL", "g_d4door", 0, "GENERATE", "V<-420,10,-340>/V<0,0,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 1, "GENERATE", "V<-680,10,-200>/V<0,90,0>/SQ_BUTTON")
be:sd("MODELCTRL", "g_d4door", 2, "GENERATE", "V<-660,10,-180>/V<0,0,0>/SQ_BUTTON")
be:sd("MODELCTRL", "g_d4door", 3, "GENERATE", "V<-540,10,-100>/V<0,0,0>/SQ_BUTTON")
be:sd("MODELCTRL", "g_d4door", 4, "GENERATE", "V<-560,10,-80>/V<0,90,0>/SQ_BUTTON")
be:sd("MODELCTRL", "g_d4door", 5, "GENERATE", "V<-400,35,120>/V<0,90,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 6, "GENERATE", "V<-200,35,120>/V<0,90,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 7, "GENERATE", "V<-300,35,20>/V<0,0,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 8, "GENERATE", "V<-300,35,140>/V<0,0,0>/SQ_BUTTON")
be:sd("MODELCTRL", "g_d4door", 9, "GENERATE", "V<-260,10,260>/V<0,0,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 10, "GENERATE", "V<-320,10,360>/V<0,90,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 11, "GENERATE", "V<-200,10,360>/V<0,90,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 12, "GENERATE", "V<-200,10,440>/V<0,90,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 13, "GENERATE", "V<100,10,140>/V<0,0,0>/SQ_BUTTON")
be:sd("MODELCTRL", "g_d4door", 14, "GENERATE", "V<160,10,120>/V<0,90,0>/SQ_BOSS")
be:sd("MODELCTRL", "g_d4door", 15, "GENERATE", "V<200,35,280>/V<0,90,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 16, "GENERATE", "V<325,10,280>/V<0,90,0>/SQ_BUTTON")
be:sd("MODELCTRL", "g_d4door", 17, "GENERATE", "V<355,10,280>/V<0,90,0>/SQ_BUTTON")
be:sd("MODELCTRL", "g_d4door", 18, "GENERATE", "V<340,10,265>/V<0,0,0>/SQ_BUTTON")
be:sd("MODELCTRL", "g_d4door", 19, "GENERATE", "V<340,10,295>/V<0,0,0>/SQ_BUTTON")
be:sd("MODELCTRL", "g_d4door", 20, "GENERATE", "V<280,10,440>/V<0,90,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 21, "GENERATE", "V<660,10,-580>/V<0,0,0>/SQ_BOSS")
be:sd("MODELCTRL", "g_d4door", 22, "GENERATE", "V<660,10,-780>/V<0,0,0>/SQ_CLEAR")
-- Barriers: g_dbarrierp are the posts, g_dbarrierw2 to g_dbarrierw9 the barriers between them.
be:sd("MODELCTRL", "g_dbarrierp", 0, "GENERATE", "V<-465,10,-240>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbarrierp", 1, "GENERATE", "V<-415,10,-240>/V<0,180,0>")
be:sd("MODELCTRL", "g_dbarrierp", 2, "GENERATE", "V<-625,10,75>/V<0,-45,0>")
be:sd("MODELCTRL", "g_dbarrierp", 3, "GENERATE", "V<-535,10,75>/V<0,-135,0>")
be:sd("MODELCTRL", "g_dbarrierp", 4, "GENERATE", "V<-605,10,95>/V<0,135,0>")
be:sd("MODELCTRL", "g_dbarrierp", 5, "GENERATE", "V<-555,10,95>/V<0,45,0>")
be:sd("MODELCTRL", "g_dbarrierp", 6, "GENERATE", "V<-605,10,145>/V<0,-135,0>")
be:sd("MODELCTRL", "g_dbarrierp", 7, "GENERATE", "V<-555,10,145>/V<0,-45,0>")
be:sd("MODELCTRL", "g_dbarrierp", 8, "GENERATE", "V<-625,10,165>/V<0,45,0>")
be:sd("MODELCTRL", "g_dbarrierp", 9, "GENERATE", "V<-535,10,165>/V<0,135,0>")
be:sd("MODELCTRL", "g_dbarrierp", 10, "GENERATE", "V<-600,10,100>/V<0,-45,0>")
be:sd("MODELCTRL", "g_dbarrierp", 11, "GENERATE", "V<-560,10,100>/V<0,-135,0>")
be:sd("MODELCTRL", "g_dbarrierp", 12, "GENERATE", "V<-600,10,140>/V<0,45,0>")
be:sd("MODELCTRL", "g_dbarrierp", 13, "GENERATE", "V<-560,10,140>/V<0,135,0>")
be:sd("MODELCTRL", "g_dbarrierw2", 0, "GENERATE", "V<-451,10,-240>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbarrierw3", 0, "GENERATE", "V<-429,10,-240>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbarrierw8", 0, "GENERATE", "V<-580,10,120>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbarrierw9", 0, "GENERATE", "V<-580,10,120>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbarrierw9", 1, "GENERATE", "V<-580,10,120>/V<0,90,0>")
-- The ten buttons that open doors or switch off a barrier; their flags are 237 to 246.
be:sd("MODELCTRL", "g_dbutton1", 0, "GENERATE", "V<-660,10,-200>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 1, "GENERATE", "V<-660,10,-165>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 2, "GENERATE", "V<-575,10,-80>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 3, "GENERATE", "V<-540,10,-80>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 4, "GENERATE", "V<-615,10,120>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 5, "GENERATE", "V<-580,10,85>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 6, "GENERATE", "V<-300,10,165>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 7, "GENERATE", "V<100,10,155>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 8, "GENERATE", "V<305,10,280>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton1", 9, "GENERATE", "V<340,10,245>/V<0,0,0>")
-- Damage floors and, below, laser guns: they are switched on only while a player stands in their area (matt01.lua to
-- matt07.lua).
be:sd("MODELCTRL", "g_ddamagefloor", 0, "GENERATE", "V<-380,10,390>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 1, "GENERATE", "V<-420,10,420>/V<0,0,0>")
be:sd("MODELCTRL", "g_ddamagefloor", 2, "GENERATE", "V<-380,10,450>/V<0,0,0>")
be:sd("MODELCTRL", "g_dhpheal", 0, "GENERATE", "V<660,10,-520>/V<0,0,0>")
be:sd("MODELCTRL", "g_dhphealeffect", 0, "GENERATE", "V<660,10,-520>/V<0,0,0>")
be:sd("MODELCTRL", "g_dlasergun", 0, "GENERATE", "V<-540,10,-325>/V<0,0,0>")
be:sd("MODELCTRL", "g_dlasergun", 1, "GENERATE", "V<-625,10,0>/V<0,90,0>")
be:sd("MODELCTRL", "g_dlasergun", 2, "GENERATE", "V<-75,10,100>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dlasergun", 3, "GENERATE", "V<-40,10,100>/V<0,0,0>")
be:sd("MODELCTRL", "g_dlasergun", 4, "GENERATE", "V<-75,10,140>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dlasergun", 5, "GENERATE", "V<-5,10,140>/V<0,180,0>")
be:sd("MODELCTRL", "g_dreturngate", 0, "GENERATE", "V<660,10,-870>/V<0,0,0>")
-- A button on the wall that opens door 13, the same door as button 7.
be:sd("MODELCTRL", "g_dwbutton1", 0, "GENERATE", "V<20,10,25>/V<0,180,0>")
-- Flags 209 to 236: box groups 1 to 28 are finished. Only the others are put there.
for ramNo = 1, 28 do
    if be:FLGisOn(ramNo + 208) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", format("GBOX-E%02d", ramNo))
    end
end
-- Flag 247: the breakable wall is destroyed. While it stands, the g_dcap object hides the place behind it.
if be:FLGisOn(247) ~= 1 then
    be:sd("MODELCTRL", "g_d4bkwall", 0, "GENERATE", "V<20,10,65>/V<0,0,0>/SQ_CUTRIGHT")
    be:sd("MODELCTRL", "g_dcap", 0, "GENERATE", "V<20,0,40>/V<0,0,0>")
end
-- Flags 248 and 249: the g_dscrap objects 0 and 1 have been destroyed by a thunder attack.
if be:FLGisOn(248) ~= 1 then
    be:sd("MODELCTRL", "g_dscrap", 0, "GENERATE", "V<-460,10,20>/V<0,90,0>")
end
if be:FLGisOn(249) ~= 1 then
    be:sd("MODELCTRL", "g_dscrap", 1, "GENERATE", "V<-160,35,120>/V<0,90,0>")
end
-- Flag 188: enemy group 2 is beaten. SQ_SILENTON shows the door as open already; its invisible wall no longer blocks.
-- The next flags work the same way.
if be:FLGisOn(188) == 1 then
    be:sd("MODELCTRL", "g_d4door", 0, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
end
-- Flag 195: enemy group 9 is beaten.
if be:FLGisOn(195) == 1 then
    be:sd("MODELCTRL", "g_d4door", 5, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d4door", 6, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d4door", 7, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT")
end
-- Flag 196: enemy group 10 is beaten.
if be:FLGisOn(196) == 1 then
    be:sd("MODELCTRL", "g_d4door", 10, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d4door", 11, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT")
end
-- Flag 198: enemy group 12 is beaten.
if be:FLGisOn(198) == 1 then
    be:sd("MODELCTRL", "g_d4door", 12, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall13", 0, "OFFHIT")
end
-- Flag 201: enemy group 15 is beaten.
if be:FLGisOn(201) == 1 then
    be:sd("MODELCTRL", "g_d4door", 15, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall16", 0, "OFFHIT")
end
-- Flag 203: enemy group 17 is beaten.
if be:FLGisOn(203) == 1 then
    be:sd("MODELCTRL", "g_d4door", 20, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall21", 0, "OFFHIT")
end
-- Flag 208: the boss LordKnightmon is beaten; door 22 leads on to the return gate.
if be:FLGisOn(208) == 1 then
    be:sd("MODELCTRL", "g_d4door", 22, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall23", 0, "OFFHIT")
end
-- Flag 237: button 0 is pressed, which opens door 1. A button not yet pressed is switched on, ready for use.
if be:FLGisOn(237) == 1 then
    be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d4door", 1, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
else
    be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_POWERON")
end
if be:FLGisOn(238) == 1 then
    be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_SILENTON")
    -- Door 2 needs both buttons 0 and 1.
    if be:FLGisOn(237) == 1 then
        be:sd("MODELCTRL", "g_d4door", 2, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
    end
else
    be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_POWERON")
end
if be:FLGisOn(239) == 1 then
    be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_SILENTON")
    -- Door 4 needs both buttons 2 and 3; button 3 alone opens door 3.
    if be:FLGisOn(240) == 1 then
        be:sd("MODELCTRL", "g_d4door", 4, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
    end
else
    be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_POWERON")
end
if be:FLGisOn(240) == 1 then
    be:sd("MODELCTRL", "g_dbutton1", 3, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d4door", 3, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
else
    be:sd("MODELCTRL", "g_dbutton1", 3, "SQ_POWERON")
end
-- Flags 241 and 242: buttons 4 and 5 are pressed. Each switches off one of the two crossing barriers g_dbarrierw9.
if be:FLGisOn(241) == 1 then
    be:sd("MODELCTRL", "g_dbutton1", 4, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "barrierwall3", 0, "OFFHIT")
else
    be:sd("MODELCTRL", "g_dbutton1", 4, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbarrierw9", 1, "SQ_POWERON")
end
if be:FLGisOn(242) == 1 then
    be:sd("MODELCTRL", "g_dbutton1", 5, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "barrierwall4", 0, "OFFHIT")
else
    be:sd("MODELCTRL", "g_dbutton1", 5, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbarrierw9", 0, "SQ_POWERON")
end
-- The four inner posts are powered here if either button is pressed, even both, and not if none is. In play they go
-- off once both are pressed. Why it differs here is not known.
if be:FLGisOn(241) == 1 or be:FLGisOn(242) == 1 then
    be:sd("MODELCTRL", "g_dbarrierp", 10, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbarrierp", 11, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbarrierp", 12, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbarrierp", 13, "SQ_POWERON")
end
if be:FLGisOn(243) == 1 then
    be:sd("MODELCTRL", "g_dbutton1", 6, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d4door", 8, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT")
else
    be:sd("MODELCTRL", "g_dbutton1", 6, "SQ_POWERON")
end
-- Flag 244: button 7 or the wall button is pressed; both are shown as pressed and door 13 is open.
if be:FLGisOn(244) == 1 then
    be:sd("MODELCTRL", "g_dbutton1", 7, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_dwbutton1", 0, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d4door", 13, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall14", 0, "OFFHIT")
else
    be:sd("MODELCTRL", "g_dbutton1", 7, "SQ_POWERON")
end
-- Door 14 is open unless buttons 7 and 9 are both pressed; then it stays closed and g_door15 is set (its wall is
-- doorwall15). matg16.lua, which starts enemy group 16, reads g_door15.
if be:FLGisOn(246) == 1 and be:FLGisOn(244) == 1 then
    g_door15 = 1
else
    be:sd("MODELCTRL", "g_d4door", 14, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall15", 0, "OFFHIT")
end
-- Flag 245: button 8 is pressed, which opens doors 16 and 17.
if be:FLGisOn(245) == 1 then
    be:sd("MODELCTRL", "g_dbutton1", 8, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d4door", 16, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall17", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d4door", 17, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall18", 0, "OFFHIT")
else
    be:sd("MODELCTRL", "g_dbutton1", 8, "SQ_POWERON")
end
-- Flag 246: button 9 is pressed, which opens doors 18 and 19.
if be:FLGisOn(246) == 1 then
    be:sd("MODELCTRL", "g_dbutton1", 9, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d4door", 18, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall19", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d4door", 19, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall20", 0, "OFFHIT")
else
    be:sd("MODELCTRL", "g_dbutton1", 9, "SQ_POWERON")
end
-- Doors 5, 6, 9 and 21 always stand open at first: they shut behind the party when group 9, group 10 or the boss
-- fight begins, and open again after it.
be:sd("MODELCTRL", "g_d4door", 5, "SQ_SILENTON", 1)
be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
be:sd("MODELCTRL", "g_d4door", 6, "SQ_SILENTON", 1)
be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
be:sd("MODELCTRL", "g_d4door", 9, "SQ_SILENTON", 1)
be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT")
be:sd("MODELCTRL", "g_d4door", 21, "SQ_SILENTON", 1)
be:sd("HITLANDMODEL", "doorwall22", 0, "OFFHIT")
-- These barriers and their ten posts are on at every start, whatever the flags say.
be:sd("MODELCTRL", "g_dbarrierw2", 0, "SQ_POWERON")
be:sd("MODELCTRL", "g_dbarrierw3", 0, "SQ_POWERON")
be:sd("MODELCTRL", "g_dbarrierw8", 0, "SQ_POWERON")
for ramNo = 0, 9 do
    be:sd("MODELCTRL", "g_dbarrierp", ramNo, "SQ_POWERON")
end
be:sd("MODELCTRL", "g_dreturngate", 0, "SQ_POWERON")
-- The two safety walls let everybody through until a player enters their area (matt24.lua, matt25.lua).
be:sd("HITLANDMODEL", "safewall0", 0, "OFFHIT")
be:sd("HITLANDMODEL", "safewall1", 0, "OFFHIT")
-- The screen is dark from here on; first.lua makes it light when the stage begins.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
