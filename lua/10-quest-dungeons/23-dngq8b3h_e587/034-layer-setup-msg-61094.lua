-- start.lua
-- Prepares the stage once its files are loaded: places players, doors, barriers, buttons, laser guns and other
-- devices, and starts the box groups not yet finished. Doors, buttons and barriers are put in the state that the
-- stage's flags 188 to 250 remember, so that what the party has beaten or switched stays so when it comes back.
local local_0
-- The message that the boss is beaten. It is only prepared here, this script does not show it.
mswk61094 = "TALKFONT01/font00/I<10>"
funcStartLayerSet()
-- Sets the colours of the stage's lights, depending on the light setting in the options.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<0.9,1.0,0.9>/V<1.0,0.9,1.0>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.25,0.18,0.25>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
-- The 24 doors, all shut at first. The last word is the sign on the door: SQ_CLEAR beat the enemies, SQ_BUTTON find
-- the button, SQ_BOSS the boss is behind it.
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
be:sd("MODELCTRL", "g_d4door", 22, "GENERATE", "V<660,10,-780>/V<0,0,0>/SQ_BOSS")
be:sd("MODELCTRL", "g_d4door", 23, "GENERATE", "V<660,10,-980>/V<0,0,0>/SQ_CLEAR")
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
-- Ten buttons, 0 to 9. Flags 237 to 246 remember in the same order which have been hit.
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
-- Damage floors, healing place and laser guns. Floors and guns are switched on by the areas matt01 to matt07 while
-- somebody is there.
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
-- The return gate, and the wall button that does the same as floor button 7.
be:sd("MODELCTRL", "g_dreturngate", 0, "GENERATE", "V<660,10,-1070>/V<0,0,0>")
be:sd("MODELCTRL", "g_dwbutton1", 0, "GENERATE", "V<20,10,25>/V<0,180,0>")
-- Box groups 1 to 28: flags 209 to 236 are set when a group is finished, and a finished group is not put out again.
for ramNo = 1, 28 do
    if be:FLGisOn(ramNo + 208) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", format("GBOX-H%02d", ramNo))
    end
end
-- Flag 247: the breakable wall has been destroyed. While it is off, the wall and the g_dcap object that goes with it
-- are put up.
if be:FLGisOn(247) ~= 1 then
    be:sd("MODELCTRL", "g_d4bkwall", 0, "GENERATE", "V<20,10,65>/V<0,0,0>/SQ_CUTRIGHT")
    be:sd("MODELCTRL", "g_dcap", 0, "GENERATE", "V<20,0,40>/V<0,0,0>")
end
-- Flags 248 and 249: g_dscrap object 0 or 1 has been destroyed by a thunder hit. It is put out only while its flag is
-- off.
if be:FLGisOn(248) ~= 1 then
    be:sd("MODELCTRL", "g_dscrap", 0, "GENERATE", "V<-460,10,20>/V<0,90,0>")
end
if be:FLGisOn(249) ~= 1 then
    be:sd("MODELCTRL", "g_dscrap", 1, "GENERATE", "V<-160,35,120>/V<0,90,0>")
end
-- Flag 188: enemy group 2 is finished. SQ_SILENTON shows door 0 already open; doorwall01 is the invisible wall in it,
-- numbered one higher.
if be:FLGisOn(188) == 1 then
    be:sd("MODELCTRL", "g_d4door", 0, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
end
-- Flag 195: enemy group 9 is finished, doors 5 to 7 are open.
if be:FLGisOn(195) == 1 then
    be:sd("MODELCTRL", "g_d4door", 5, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d4door", 6, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d4door", 7, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT")
end
-- Flag 196: enemy group 10 is finished, doors 10 and 11 are open. Door 9 is opened further down in any case.
if be:FLGisOn(196) == 1 then
    be:sd("MODELCTRL", "g_d4door", 10, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d4door", 11, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT")
end
-- Flag 198: enemy group 12 is finished, door 12 is open.
if be:FLGisOn(198) == 1 then
    be:sd("MODELCTRL", "g_d4door", 12, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall13", 0, "OFFHIT")
end
-- Flag 201: enemy group 15 is finished, door 15 is open.
if be:FLGisOn(201) == 1 then
    be:sd("MODELCTRL", "g_d4door", 15, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall16", 0, "OFFHIT")
end
-- Flag 203: enemy group 17 is finished, door 20 is open.
if be:FLGisOn(203) == 1 then
    be:sd("MODELCTRL", "g_d4door", 20, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall21", 0, "OFFHIT")
end
-- Flag 208: the first fight with the boss LordKnightmon is won, door 22 is open.
if be:FLGisOn(208) == 1 then
    be:sd("MODELCTRL", "g_d4door", 22, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall23", 0, "OFFHIT")
end
-- Flag 250: the second fight with LordKnightmon is won, door 23 is open.
if be:FLGisOn(250) == 1 then
    be:sd("MODELCTRL", "g_d4door", 23, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall24", 0, "OFFHIT")
end
-- Flag 237: button 0 was hit, door 1 is open. A button not yet hit gets SQ_POWERON, so that it is ready for use.
if be:FLGisOn(237) == 1 then
    be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d4door", 1, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
else
    be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_POWERON")
end
-- Flag 238: button 1 was hit. Door 2 needs both buttons 0 and 1.
if be:FLGisOn(238) == 1 then
    be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_SILENTON")
    if be:FLGisOn(237) == 1 then
        be:sd("MODELCTRL", "g_d4door", 2, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
    end
else
    be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_POWERON")
end
-- Flag 239: button 2 was hit. Door 4 needs both buttons 2 and 3.
if be:FLGisOn(239) == 1 then
    be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_SILENTON")
    if be:FLGisOn(240) == 1 then
        be:sd("MODELCTRL", "g_d4door", 4, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
    end
else
    be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_POWERON")
end
-- Flag 240: button 3 was hit, which alone opens door 3.
if be:FLGisOn(240) == 1 then
    be:sd("MODELCTRL", "g_dbutton1", 3, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d4door", 3, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
else
    be:sd("MODELCTRL", "g_dbutton1", 3, "SQ_POWERON")
end
-- Flag 241: button 4 was hit. Its barrier (g_dbarrierw9 copy 1) stays off and can be passed.
if be:FLGisOn(241) == 1 then
    be:sd("MODELCTRL", "g_dbutton1", 4, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "barrierwall3", 0, "OFFHIT")
else
    be:sd("MODELCTRL", "g_dbutton1", 4, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbarrierw9", 1, "SQ_POWERON")
end
-- Flag 242: button 5 was hit. Its barrier (g_dbarrierw9 copy 0) stays off and can be passed.
if be:FLGisOn(242) == 1 then
    be:sd("MODELCTRL", "g_dbutton1", 5, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "barrierwall4", 0, "OFFHIT")
else
    be:sd("MODELCTRL", "g_dbutton1", 5, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbarrierw9", 0, "SQ_POWERON")
end
-- Posts 10 to 13 are switched on if either button was hit, not if neither was. In play, hitting both switches them
-- off. Why it differs here is not known.
if be:FLGisOn(241) == 1 or be:FLGisOn(242) == 1 then
    be:sd("MODELCTRL", "g_dbarrierp", 10, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbarrierp", 11, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbarrierp", 12, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dbarrierp", 13, "SQ_POWERON")
end
-- Flag 243: button 6 was hit, door 8 is open.
if be:FLGisOn(243) == 1 then
    be:sd("MODELCTRL", "g_dbutton1", 6, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d4door", 8, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT")
else
    be:sd("MODELCTRL", "g_dbutton1", 6, "SQ_POWERON")
end
-- Flag 244: floor button 7 or the wall button was hit. Both then show as on, and door 13 is open.
if be:FLGisOn(244) == 1 then
    be:sd("MODELCTRL", "g_dbutton1", 7, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_dwbutton1", 0, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d4door", 13, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall14", 0, "OFFHIT")
else
    be:sd("MODELCTRL", "g_dbutton1", 7, "SQ_POWERON")
end
-- Door 14 (boss sign) stands open until flags 244 and 246 are both on; then it stays shut and g_door15 is 1. What
-- g_door15 is used for is not known.
if be:FLGisOn(246) == 1 and be:FLGisOn(244) == 1 then
    g_door15 = 1
else
    be:sd("MODELCTRL", "g_d4door", 14, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall15", 0, "OFFHIT")
end
-- Flag 245: button 8 was hit, doors 16 and 17 are open.
if be:FLGisOn(245) == 1 then
    be:sd("MODELCTRL", "g_dbutton1", 8, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d4door", 16, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall17", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d4door", 17, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall18", 0, "OFFHIT")
else
    be:sd("MODELCTRL", "g_dbutton1", 8, "SQ_POWERON")
end
-- Flag 246: button 9 was hit, doors 18 and 19 are open.
if be:FLGisOn(246) == 1 then
    be:sd("MODELCTRL", "g_dbutton1", 9, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d4door", 18, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall19", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d4door", 19, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall20", 0, "OFFHIT")
else
    be:sd("MODELCTRL", "g_dbutton1", 9, "SQ_POWERON")
end
-- Doors 5, 6, 9 and 21 always start open. They are shut only when a fight begins: 5 and 6 for group 9, 9 for group
-- 10, 21 for the first boss fight.
be:sd("MODELCTRL", "g_d4door", 5, "SQ_SILENTON", 1)
be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
be:sd("MODELCTRL", "g_d4door", 6, "SQ_SILENTON", 1)
be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
be:sd("MODELCTRL", "g_d4door", 9, "SQ_SILENTON", 1)
be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT")
be:sd("MODELCTRL", "g_d4door", 21, "SQ_SILENTON", 1)
be:sd("HITLANDMODEL", "doorwall22", 0, "OFFHIT")
-- These barriers and posts 0 to 9 are always switched on; no flag is asked.
be:sd("MODELCTRL", "g_dbarrierw2", 0, "SQ_POWERON")
be:sd("MODELCTRL", "g_dbarrierw3", 0, "SQ_POWERON")
be:sd("MODELCTRL", "g_dbarrierw8", 0, "SQ_POWERON")
for ramNo = 0, 9 do
    be:sd("MODELCTRL", "g_dbarrierp", ramNo, "SQ_POWERON")
end
be:sd("MODELCTRL", "g_dreturngate", 0, "SQ_POWERON")
-- Both safewalls start passable; areas matt24 and matt25 make them solid while somebody is there.
be:sd("HITLANDMODEL", "safewall0", 0, "OFFHIT")
be:sd("HITLANDMODEL", "safewall1", 0, "OFFHIT")
-- The picture is dark from the first moment; first.lua fades it in.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
