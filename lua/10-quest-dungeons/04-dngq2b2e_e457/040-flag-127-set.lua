-- gene08.lua
-- When enemy group 8 is finished, sets flag 127: matg07.lua does not start the group again, and pharaoh coffin 0
-- stands open when the stage is next set up. If the players have together defeated the quest's total of enemies, also
-- sets flag 144 (quest won), tells them to return to the lobby for the reward and stops the timer.
be:FLGset(127, 1)
local local_0
local total = 0
-- Counters 3 to 6 hold how many enemies each of the four players has defeated.
for counterNo = 3, 6 do
    total = total + be:COUNTERget(counterNo)
end
-- The quest's total, 279, set in start.lua.
if total >= g_enemyAmount then
    -- -1 means that a shop or status window is open: it is closed first, and the scene waits until it is gone.
    if be:DMgetCount() == -1 then
        be:sd("SUBWND", nil, -1, "REMOVE")
        be:DMchkSD("SUBWND", nil, -1, "ISRUN", "!=0")
    end
    -- Flag 144: all enemies are defeated. From now on the timer stays stopped, also after a declined exit or a new
    -- start of the stage.
    be:FLGset(144, 1)
    be:sd("MODELCTRL", "i_timenm0", 0, "SQ_BLINK")
    -- Everybody stands still while the message is read; the players' displays are hidden.
    be:sd("MODELCTRL", nil, -1, "OFCTRL")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "GENERATE", "SQ_OPEN")
    be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "TALKFONT01/font00/CENTER")
    g_talk = "mess"
    g_page = 0
    g_messPlayerNo = 0
    -- Waits until the message window is there and has finished opening.
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "!=0")
    -- The message: all enemies are defeated, return to the lobby for the reward.
    funcOneMessage(mswk61007)
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
    -- Play goes on; a second later the blinking timer stops.
    be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL")
    be:DMsetSD("MODELCTRL", "i_timenm0", 0, "SQ_STOP", 60)
    be:DMrun()
end
