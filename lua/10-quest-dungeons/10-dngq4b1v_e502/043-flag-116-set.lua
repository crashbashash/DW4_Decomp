-- matt08.lua
-- When a player enters or leaves the area and not all players are in it, shows a one-page message once, while players
-- and enemies stand still. Flag 116 (message shown) keeps it from coming again; no other script of this stage asks
-- for it. What the message says, and so why it is tied to players being outside the area, is not known from the
-- scripts.

-- Somebody is outside the area, and the message was not shown yet. For a player alone this is so only when he leaves
-- the area.
if be:MATisAllPlayer() ~= 1 and be:FLGisOn(116) ~= 1 then
    -- -1: no scene is playing, but a shop or status window is open. It is closed first, and the scene waits until it
    -- is gone.
    if be:DMgetCount() == -1 then
        be:sd("SUBWND", nil, -1, "REMOVE")
        be:DMchkSD("SUBWND", nil, -1, "ISRUN", "!=0")
    end
    be:sd("PLAYER", nil, -1, "OFCTRL")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    -- Hides the players' displays while the message is shown.
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "GENERATE", "SQ_OPEN")
    be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "TALKFONT01/font00/CENTER")
    -- Needed by funcOneMessage: a plain message window, and player 0 is the one who presses the button. g_page is not
    -- used here.
    g_talk = "mess"
    g_page = 0
    g_messPlayerNo = 0
    -- Waits until the message window is there and has finished opening.
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "!=0")
    be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWAIT", 15)
    -- The words are not in the scripts; 'make mod-tables' writes them to tables/texts/, under the name mswk61068.
    funcOneMessage(mswk61068)
    -- After the button the window closes, the displays come back, and players and enemies may act again.
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
    be:DMsetSD("PLAYER", nil, -1, "SQ_WAIT", 15)
    be:DMsetSD("PLAYER", nil, -1, "ONCTRL", 15)
    be:DMsetSD("ENEMY", nil, -1, "ONCTRL", 15)
    be:DMrun()
    -- Set at once, while the scene is still playing. The flag is saved, so the message stays away on later visits
    -- until the start of another dungeon or quest clears flags 100 to 299.
    be:FLGset(116, 1)
    -- The area is dead for the rest of this stay: it has nothing else to do once the message was shown.
    be:MATsetRun(0)
end
