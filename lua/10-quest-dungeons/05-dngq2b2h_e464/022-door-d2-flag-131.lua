-- gene12.lua
-- Runs when enemy group 12 is finished: opens door 3, breaks the g_dcap objects there if breakable wall 3 still
-- stands, and sets flag 131 so that matg10.lua does not start the group again. If the players' kills have reached the
-- stage's target, it also sets flag 144 (target reached), stops the quest timer for good and shows a message.
local local_0
-- Door 3 opens after half a second; its invisible wall goes a little later.
be:sd("MODELCTRL", "g_d2door", 3, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
-- Flag 141: breakable wall 3 is destroyed. If it is, ded_g_d2bkwall.lua has already broken these objects.
if be:FLGisOn(141) ~= 1 then
    -- g_dcap are flat lids that hide a room; breaking 23 to 29 lets the players see the one that is now open.
    for ramNo = 23, 29 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
end
-- Flag 131: group 12 is finished. matg10.lua starts it only while this is off, and a later break of wall 3 leaves the
-- lids alone.
be:FLGset(131, 1)
local total = 0
-- Counters 3 to 6 are the kills of players 1 to 4, also shown on the screen.
for counterNo = 3, 6 do
    total = total + be:COUNTERget(counterNo)
end
-- g_enemyAmount is the number of kills the quest asks for. start.lua sets it to 302.
if total >= g_enemyAmount then
    -- -1: no scene is playing, but a shop or status window is open. It is closed first, and the scene waits until it
    -- is gone.
    if be:DMgetCount() == -1 then
        be:sd("SUBWND", nil, -1, "REMOVE")
        be:DMchkSD("SUBWND", nil, -1, "ISRUN", "!=0")
    end
    -- Flag 144: target reached. From now on first.lua keeps the timer stopped, and Guilmon's talk and the exit
    -- matz02.lua no longer restart it.
    be:FLGset(144, 1)
    -- The quest timer blinks while the message is shown; all models stand still.
    be:sd("MODELCTRL", "i_timenm0", 0, "SQ_BLINK")
    be:sd("MODELCTRL", nil, -1, "OFCTRL")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "GENERATE", "SQ_OPEN")
    be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "TALKFONT01/font00/CENTER")
    -- State of the message window, set anew before each message. g_talk is read by the stage's function library,
    -- func.lua.
    g_talk = "mess"
    g_page = 0
    g_messPlayerNo = 0
    -- Three waits: until the window is there, until it begins to open, until it is fully open.
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "!=0")
    -- The message for reaching the target: 'All enemies were defeated! Return to the lobby and receive a reward!'
    funcOneMessage(mswk61007)
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
    be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL")
    -- The timer stops for good; the players can go on moving in the stage.
    be:DMsetSD("MODELCTRL", "i_timenm0", 0, "SQ_STOP", 60)
    be:DMrun()
end
