-- start.lua
-- Sets up the stage once its files are loaded: players, light, doors, buttons, healing places, Trailmon lines and
-- boxes. The saved flags decide which doors are already open and which boxes and objects are left out. If the
-- recorder has shown the map before (flag 294), it is brought up again.
local local_0
funcStartLayerSet()
-- The colours of the light are changed only if the light setting in the options is not 0.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<0.9,1.0,0.9>/V<1.0,0.9,1.0>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.25,0.18,0.25>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
-- Entrance 5 has a special arrival, which first.lua plays; until then the players are hidden.
if be:PLAYERgetPos() == 5 then
    be:sd("PLAYER", nil, -1, "SQ_HIDE")
else
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
end
-- The fifteen doors, 0 to 14. The invisible wall of a door has the door's number plus 1.
be:sd("MODELCTRL", "g_d4door", 0, "GENERATE", "V<260,125,120>/V<0,90,0>")
be:sd("MODELCTRL", "g_d4door", 1, "GENERATE", "V<460,125,120>/V<0,90,0>")
be:sd("MODELCTRL", "g_d4door", 2, "GENERATE", "V<700,100,80>/V<0,90,0>")
be:sd("MODELCTRL", "g_d4door", 3, "GENERATE", "V<340,125,960>/V<0,90,0>")
be:sd("MODELCTRL", "g_d4door", 4, "GENERATE", "V<180,100,840>/V<0,90,0>")
be:sd("MODELCTRL", "g_d4door", 5, "GENERATE", "V<40,100,780>/V<0,0,0>")
be:sd("MODELCTRL", "g_d4door", 6, "GENERATE", "V<-20,100,840>/V<0,90,0>")
be:sd("MODELCTRL", "g_d4door", 7, "GENERATE", "V<-440,125,500>/V<0,0,0>")
be:sd("MODELCTRL", "g_d4door", 8, "GENERATE", "V<160,100,340>/V<0,0,0>")
be:sd("MODELCTRL", "g_d4door", 9, "GENERATE", "V<-440,100,180>/V<0,0,0>")
be:sd("MODELCTRL", "g_d4door", 10, "GENERATE", "V<-560,100,20>/V<0,0,0>")
be:sd("MODELCTRL", "g_d4door", 11, "GENERATE", "V<-600,100,-220>/V<0,0,0>")
be:sd("MODELCTRL", "g_d4door", 12, "GENERATE", "V<-440,125,-380>/V<0,0,0>")
be:sd("MODELCTRL", "g_d4door", 13, "GENERATE", "V<-200,100,-780>/V<0,0,0>")
be:sd("MODELCTRL", "g_d4door", 14, "GENERATE", "V<-200,100,-980>/V<0,0,0>")
-- The place that restores HP; g_dmpheal further down restores MP.
be:sd("MODELCTRL", "g_dhpheal", 0, "GENERATE", "V<-200,100,-720>/V<0,0,0>")
be:sd("MODELCTRL", "g_dhphealeffect", 0, "GENERATE", "V<-200,100,-720>/V<0,0,0>")
-- Four laser guns and their bases; matt01.lua to matt04.lua switch them on while a player is near.
be:sd("MODELCTRL", "g_dlaserbs", 0, "GENERATE", "V<-200,100,755>/V<0,0,0>")
be:sd("MODELCTRL", "g_dlaserbs", 1, "GENERATE", "V<-155,100,755>/V<0,0,0>")
be:sd("MODELCTRL", "g_dlaserbs", 2, "GENERATE", "V<-285,100,-465>/V<0,90,0>")
be:sd("MODELCTRL", "g_dlaserbs", 3, "GENERATE", "V<-115,100,-525>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dlasergun", 0, "GENERATE", "V<-200,100,755>/V<0,0,0>")
be:sd("MODELCTRL", "g_dlasergun", 1, "GENERATE", "V<-155,100,755>/V<0,0,0>")
be:sd("MODELCTRL", "g_dlasergun", 2, "GENERATE", "V<-285,100,-465>/V<0,90,0>")
be:sd("MODELCTRL", "g_dlasergun", 3, "GENERATE", "V<-115,100,-525>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dmpheal", 0, "GENERATE", "V<-200,100,-200>/V<0,0,0>")
be:sd("MODELCTRL", "g_dmphealeffect", 0, "GENERATE", "V<-200,100,-200>/V<0,0,0>")
be:sd("MODELCTRL", "g_dreturngate", 0, "GENERATE", "V<-200,100,-1070>/V<0,0,0>")
-- The three buttons that open doors 4, 8 and 10 when hit.
be:sd("MODELCTRL", "g_dwbutton1", 0, "GENERATE", "V<160,100,825>/V<0,180,0>")
be:sd("MODELCTRL", "g_dwbutton1", 1, "GENERATE", "V<175,100,360>/V<0,90,0>")
be:sd("MODELCTRL", "g_dwbutton1", 2, "GENERATE", "V<-545,100,115>/V<0,90,0>")
-- The pad for the Gate Disk; it has no power until enemy group 2 is beaten.
be:sd("MODELCTRL", "g_security", 0, "GENERATE", "V<360,125,120>/V<0,0,0>")
-- Three r_dmvmark1 objects, each with a movement of its own; what they look like is not known.
be:sd("MODELCTRL", "r_dmvmark1", 0, "GENERATE", "V<-200,100,840>/V<0,0,0>")
be:sd("MODELCTRL", "r_dmvmark1", 1, "GENERATE", "V<-295,100,875>/V<0,0,0>")
be:sd("MODELCTRL", "r_dmvmark1", 2, "GENERATE", "V<-170,99.9,-435>/V<0,0,0>")
be:sd("MODELCTRL", "g_drailscaffold", 0, "GENERATE", "V<0,0,0>/V<0,0,0>")
be:sd("MODELCTRL", "g_drailscaffold", 1, "GENERATE", "V<0,0,0>/V<0,0,0>")
be:sd("MODELCTRL", "g_drailscaffold", 2, "GENERATE", "V<0,0,0>/V<0,0,0>")
-- The two Trailmon and their rails: copy 0 is the first line, copy 1 the second.
be:sd("MODELCTRL", "g_dtrailmon", 0, "GENERATE", "V<0,0,0>/V<0,0,0>")
be:sd("MODELCTRL", "g_dtrailmon", 1, "GENERATE", "V<0,0,0>/V<0,0,0>")
be:sd("MODELCTRL", "r_drail02", 0, "GENERATE", "V<490,0,480>/V<0,0,0>")
be:sd("MODELCTRL", "r_drail02", 1, "GENERATE", "V<-485,0,80>/V<0,0,0>")
-- Flag 210 (a player has been in the area of matt21.lua) is off: g_dcap objects lie over the far end of the second
-- line.
if be:FLGisOn(210) ~= 1 then
    be:sd("MODELCTRL", "g_dcap", 0, "GENERATE", "V<-960,90,-80>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 1, "GENERATE", "V<-920,90,-80>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 2, "GENERATE", "V<-880,90,-80>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 3, "GENERATE", "V<-960,90,-40>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 4, "GENERATE", "V<-920,90,-40>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 5, "GENERATE", "V<-880,90,-40>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 6, "GENERATE", "V<-920,90,0>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 7, "GENERATE", "V<-960,90,40>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 8, "GENERATE", "V<-920,90,40>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 9, "GENERATE", "V<-880,90,40>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 10, "GENERATE", "V<-1000,90,80>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 11, "GENERATE", "V<-960,90,80>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 12, "GENERATE", "V<-920,90,80>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 13, "GENERATE", "V<-880,90,80>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 14, "GENERATE", "V<-840,90,80>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 15, "GENERATE", "V<-960,90,120>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 16, "GENERATE", "V<-920,90,120>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 17, "GENERATE", "V<-880,90,120>/V<0,0,0>")
end
-- Flag 209 (a player has been in the area of matt20.lua) is off: the same for the far end of the first line.
if be:FLGisOn(209) ~= 1 then
    be:sd("MODELCTRL", "g_dcap", 18, "GENERATE", "V<840,90,320>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 19, "GENERATE", "V<880,90,320>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 20, "GENERATE", "V<920,90,320>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 21, "GENERATE", "V<840,90,360>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 22, "GENERATE", "V<880,90,360>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 23, "GENERATE", "V<920,90,360>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 24, "GENERATE", "V<880,90,400>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 25, "GENERATE", "V<840,90,440>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 26, "GENERATE", "V<880,90,440>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 27, "GENERATE", "V<920,90,440>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 28, "GENERATE", "V<800,90,480>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 29, "GENERATE", "V<840,90,480>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 30, "GENERATE", "V<880,90,480>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 31, "GENERATE", "V<920,90,480>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 32, "GENERATE", "V<960,90,480>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 33, "GENERATE", "V<840,90,520>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 34, "GENERATE", "V<880,90,520>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcap", 35, "GENERATE", "V<920,90,520>/V<0,0,0>")
end
-- Three recorders; talking to one shows the map of this block.
be:sd("MODELCTRL", "n_recorderdng", 0, "GENERATE", "V<40,100,445>/V<0,0,0>")
be:sd("MODELCTRL", "n_recorderdng", 1, "GENERATE", "V<-680,100,45>/V<0,0,0>")
be:sd("MODELCTRL", "n_recorderdng", 2, "GENERATE", "V<795,100,45>/V<0,0,0>")
-- Flags 184 to 203 belong to box groups 1 to 20: a group that is finished is not put out again.
for i = 1, 20 do
    if be:FLGisOn(i + 183) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", format("GBOX-%02d", i))
    end
end
-- Flags 207 and 208: g_dscrap object 0 or 1 has been destroyed and stays away.
if be:FLGisOn(207) ~= 1 then
    be:sd("MODELCTRL", "g_dscrap", 0, "GENERATE", "V<880,100,370>/V<0,90,0>")
end
if be:FLGisOn(208) ~= 1 then
    be:sd("MODELCTRL", "g_dscrap", 1, "GENERATE", "V<-920,100,-30>/V<0,90,0>")
end
-- The sign on each closed door: SQ_CLEAR beat the enemies, SQ_BUTTON find the button, SQ_BOSS the boss is behind it.
be:sd("MODELCTRL", "g_d4door", 0, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 1, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 2, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 3, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 4, "SQ_BUTTON")
be:sd("MODELCTRL", "g_d4door", 5, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 6, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 7, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 8, "SQ_BUTTON")
be:sd("MODELCTRL", "g_d4door", 9, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 10, "SQ_BUTTON")
be:sd("MODELCTRL", "g_d4door", 11, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 12, "SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 13, "SQ_BOSS")
be:sd("MODELCTRL", "g_d4door", 14, "SQ_CLEAR")
-- Flags 204 to 206: button 0, 1 or 2 has been hit, so it is on and its door open.
if be:FLGisOn(204) == 1 then
    be:sd("MODELCTRL", "g_dwbutton1", 0, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d4door", 4, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
end
if be:FLGisOn(205) == 1 then
    be:sd("MODELCTRL", "g_dwbutton1", 1, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d4door", 8, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT")
end
if be:FLGisOn(206) == 1 then
    be:sd("MODELCTRL", "g_dwbutton1", 2, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d4door", 10, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT")
end
-- Flag 164: enemy group 2 is beaten. Doors 0 and 1 are open and the pad for the Gate Disk has power.
if be:FLGisOn(164) == 1 then
    be:sd("MODELCTRL", "g_d4door", 0, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d4door", 1, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_security", 0, "SQ_POWERON")
    g_security = 1
end
-- Flag 167: enemy group 5 is beaten, door 2 is open.
if be:FLGisOn(167) == 1 then
    be:sd("MODELCTRL", "g_d4door", 2, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
end
-- Flag 172: enemy group 10 is beaten, door 3 is open.
if be:FLGisOn(172) == 1 then
    be:sd("MODELCTRL", "g_d4door", 3, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
end
-- Flag 173: enemy group 11 is beaten, doors 5 and 6 are open.
if be:FLGisOn(173) == 1 then
    be:sd("MODELCTRL", "g_d4door", 5, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d4door", 6, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
end
-- Flag 175: enemy group 13 is beaten, door 7 is open.
if be:FLGisOn(175) == 1 then
    be:sd("MODELCTRL", "g_d4door", 7, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT")
end
-- Flag 179: enemy group 17 is beaten, door 11 is open.
if be:FLGisOn(179) == 1 then
    be:sd("MODELCTRL", "g_d4door", 11, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT")
end
-- Flag 181: enemy group 19 is beaten, door 12 is open.
if be:FLGisOn(181) == 1 then
    be:sd("MODELCTRL", "g_d4door", 12, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall13", 0, "OFFHIT")
end
-- Flag 183: LordKnightmon is beaten, door 14 is open.
if be:FLGisOn(183) == 1 then
    be:sd("MODELCTRL", "g_d4door", 14, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "doorwall15", 0, "OFFHIT")
end
-- Doors 9 and 13 always start open; they shut behind the party for enemy group 16 and for the boss fight.
be:sd("MODELCTRL", "g_d4door", 9, "SQ_SILENTON")
be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT")
be:sd("MODELCTRL", "g_d4door", 13, "SQ_SILENTON")
be:sd("HITLANDMODEL", "doorwall14", 0, "OFFHIT")
be:sd("MODELCTRL", "g_dreturngate", 0, "SQ_POWERON")
be:sd("MODELCTRL", "g_drailscaffold", 0, "SQ_POWERON")
be:sd("MODELCTRL", "g_drailscaffold", 1, "SQ_POWERON")
be:sd("MODELCTRL", "g_drailscaffold", 2, "SQ_POWERON")
be:sd("MODELCTRL", "r_dmvmark1", 0, "SQ_POWERON1")
-- This one starts 139 frames later, a little over two seconds; why is not known.
be:sd("MODELCTRL", "r_dmvmark1", 1, "SQ_POWERON2", 139)
be:sd("MODELCTRL", "r_dmvmark1", 2, "SQ_POWERON3")
-- Both Trailmon stay hidden until a run starts.
be:sd("MODELCTRL", "g_dtrailmon", 0, "SQ_HIDE")
be:sd("MODELCTRL", "g_dtrailmon", 1, "SQ_HIDE")
-- The picture is dark at once; first.lua fades it in.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
-- Flag 294: a recorder has shown the map of this block. The map and a cursor for each player come up again.
if be:FLGisOn(294) == 1 then
    if be:MDLisLive("j_map412b4", 0) == 0 then
        be:DMsetSD("MODELCTRL", "j_map412b4", 0, "GENERATE", "SQ_OPEN")
    end
    local local_1
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 and be:MDLisLive("j_mapcur", playerIndex) == 0 then
            be:DMsetSD("MODELCTRL", "j_mapcur", playerIndex, "GENERATE")
        end
    end
end
