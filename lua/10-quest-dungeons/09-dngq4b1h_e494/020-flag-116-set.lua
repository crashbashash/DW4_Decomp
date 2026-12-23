-- matt08.lua
-- Shows a one-page warning that HP cannot be recovered in this dungeon, when a player enters or leaves the area while
-- not all players are in it. Players and enemies stand still until player 1 presses a button. It comes only once:
-- flag 116 (message shown) keeps it away, and no other script of this stage asks for that flag. Where the area lies
-- is not known.

-- Not when everybody is inside. So somebody playing alone gets it only on leaving the area. Why it was made this way
-- is not known.
if be:MATisAllPlayer() ~= 1 and be:FLGisOn(116) ~= 1 then
    -- -1: no scene is playing, but a shop or status window is open. It is closed first, and the scene waits until it
    -- is gone.
    if be:DMgetCount() == -1 then
        be:sd("SUBWND", nil, -1, "REMOVE")
        be:DMchkSD("SUBWND", nil, -1, "ISRUN", "!=0")
    end
    be:sd("PLAYER", nil, -1, "OFCTRL")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    -- Hides the players' displays while the message is on the screen.
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "GENERATE", "SQ_OPEN")
    be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "TALKFONT01/font00/CENTER")
    -- Read by funcOneMessage: a window without a speaker, and player 1 (number 0) presses the button. g_page is not
    -- used here.
    g_talk = "mess"
    g_page = 0
    g_messPlayerNo = 0
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "!=0")
    be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWAIT", 15)
    -- The only page: the warning about HP. start.lua ties this name to its text.
    funcOneMessage(mswk61068)
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
    be:DMsetSD("PLAYER", nil, -1, "SQ_WAIT", 15)
    be:DMsetSD("PLAYER", nil, -1, "ONCTRL", 15)
    be:DMsetSD("ENEMY", nil, -1, "ONCTRL", 15)
    be:DMrun()
    be:FLGset(116, 1)
    -- The area is dead for the rest of this stay; flag 116 does the same for later visits.
    be:MATsetRun(0)
end
