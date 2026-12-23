-- matt08.lua
-- The first time a player enters or leaves the area while not all players stand in it, a short scene shows a warning
-- that HP cannot be recovered in this dungeon; players and enemies stand still meanwhile. Sets flag 116 (warning
-- shown) so that it does not come again; no other script of this stage asks for it. Where the area lies is not known.

-- Somebody playing alone is 'all players' on entering, so for him it comes only on leaving. Why the message is meant
-- for an incomplete party is not known.
if be:MATisAllPlayer() ~= 1 and be:FLGisOn(116) ~= 1 then
    -- -1: no scene is playing, but a shop or status window is open. It is closed first, so that it does not cover the
    -- message.
    if be:DMgetCount() == -1 then
        be:sd("SUBWND", nil, -1, "REMOVE")
        be:DMchkSD("SUBWND", nil, -1, "ISRUN", "!=0")
    end
    be:sd("PLAYER", nil, -1, "OFCTRL")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    -- The players' displays are hidden while the message window is open.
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
    be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWAIT", 15)
    -- The warning that HP cannot be recovered here. first.lua turns healing off in the menu panel when the stage
    -- begins.
    funcOneMessage(mswk61068)
    -- The window closes, the displays come back, and players and enemies may act again.
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
    be:DMsetSD("PLAYER", nil, -1, "SQ_WAIT", 15)
    be:DMsetSD("PLAYER", nil, -1, "ONCTRL", 15)
    be:DMsetSD("ENEMY", nil, -1, "ONCTRL", 15)
    be:DMrun()
    -- Flag 116: the message has been shown. The area is also switched off for the rest of this stay.
    be:FLGset(116, 1)
    be:MATsetRun(0)
end
