-- keychain.lua
-- Prince Mamemon's trade: takes nine Key Chains from player 1 and gives the next of twelve weapons or armor pieces in
-- a fixed order, unless the device folder is full. Runs from bML01055.lua when the player accepts the exchange. Flags
-- 392 to 403 record, one by one, which rewards have been handed out.
mswk25000 = "TALKFONT02/font00/I<114>"
mswk25001 = "TALKFONT02/font00/I<115>"
mswk25002 = "TALKFONT01/font00/I<116>"
mswk25003 = "TALKFONT01/font00/I<117>"
mswk25004 = "TALKFONT01/font00/I<118>"
mswk25005 = "TALKFONT01/font00/I<119>"
mswk25006 = "TALKFONT01/font00/I<120>"
mswk25007 = "TALKFONT01/font00/I<121>"
mswk25008 = "TALKFONT01/font00/I<122>"
mswk25009 = "TALKFONT01/font00/I<123>"
mswk25010 = "TALKFONT01/font00/I<124>"
mswk25011 = "TALKFONT01/font00/I<125>"
mswk25012 = "TALKFONT01/font00/I<126>"
mswk25013 = "TALKFONT01/font00/I<127>"
mswk25014 = "TALKFONT02/font00/I<128>"
mswk25015 = "TALKFONT02/font00/I<129>"
mswk25016 = "TALKFONT02/font00/I<130>"
-- One branch for each reward, all built alike: the first whose flag is still off is played. Flag 392: first reward
-- given.
if be:FLGisOn(392) == 0 then
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
    -- ISMAX: is player 1's device folder full? If it is, nothing is taken or given.
    if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
        be:FLGset(392, 1)
        -- The price: disk 11 is the Key Chain, 9 the count. Whether he has nine is not checked here.
        be:SYSctlDiskFolder("CLR", 0, 11, 9)
        -- Table, row, revision and sockets of the reward: here the Beam Magnum alpha.
        be:SYSctlDeviceFolder("SET", 0, "weapon", 200, 10, 1)
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25000)
        funcOneMessage(mswk25001)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
        -- A message without a speaker names what was given and received, with the item jingle.
        funcOpenMessage("mess")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ITEM_GET", 30)
        funcOneMessage(mswk25002)
        funcCloseMessage("mess", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25014)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        -- Starts the lobby's sounds again and brings back the players' displays.
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY")
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    -- Folder full: he asks the player to come back when there is room. The flag stays off, so the same reward waits.
    elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25015)
        funcOneMessage(mswk25016)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    end
elseif be:FLGisOn(392) == 1 and be:FLGisOn(393) == 0 then
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
    if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
        be:FLGset(393, 1)
        be:SYSctlDiskFolder("CLR", 0, 11, 9)
        -- Second reward: Cipher Core beta.
        be:SYSctlDeviceFolder("SET", 0, "armor1", 10, 20, 1)
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25000)
        funcOneMessage(mswk25001)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("mess")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ITEM_GET", 30)
        funcOneMessage(mswk25003)
        funcCloseMessage("mess", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25014)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY")
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25015)
        funcOneMessage(mswk25016)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    end
elseif be:FLGisOn(393) == 1 and be:FLGisOn(394) == 0 then
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
    if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
        be:FLGset(394, 1)
        be:SYSctlDiskFolder("CLR", 0, 11, 9)
        -- Third reward: Van Blade delta.
        be:SYSctlDeviceFolder("SET", 0, "weapon", 8, 30, 2)
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25000)
        funcOneMessage(mswk25001)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("mess")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ITEM_GET", 30)
        funcOneMessage(mswk25004)
        funcCloseMessage("mess", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25014)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY")
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25015)
        funcOneMessage(mswk25016)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    end
elseif be:FLGisOn(394) == 1 and be:FLGisOn(395) == 0 then
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
    if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
        be:FLGset(395, 1)
        be:SYSctlDiskFolder("CLR", 0, 11, 9)
        -- Fourth reward: Rune Blade gamma.
        be:SYSctlDeviceFolder("SET", 0, "weapon", 62, 40, 2)
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25000)
        funcOneMessage(mswk25001)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("mess")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ITEM_GET", 30)
        funcOneMessage(mswk25005)
        funcCloseMessage("mess", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25014)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY")
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25015)
        funcOneMessage(mswk25016)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    end
elseif be:FLGisOn(395) == 1 and be:FLGisOn(396) == 0 then
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
    if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
        be:FLGset(396, 1)
        -- Only this branch sets g_lFLG16; it lasts until the stage is left. What it is for is not known.
        g_lFLG16 = 1
        be:SYSctlDiskFolder("CLR", 0, 11, 9)
        -- Fifth reward: Element Core gamma.
        be:SYSctlDeviceFolder("SET", 0, "armor1", 20, 50, 2)
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25000)
        funcOneMessage(mswk25001)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("mess")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ITEM_GET", 30)
        funcOneMessage(mswk25006)
        funcCloseMessage("mess", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25014)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY")
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25015)
        funcOneMessage(mswk25016)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    end
elseif be:FLGisOn(396) == 1 and be:FLGisOn(397) == 0 then
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
    if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
        be:FLGset(397, 1)
        be:SYSctlDiskFolder("CLR", 0, 11, 9)
        -- Sixth reward: Yasha Glass beta.
        be:SYSctlDeviceFolder("SET", 0, "weapon", 91, 60, 2)
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25000)
        funcOneMessage(mswk25001)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("mess")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ITEM_GET", 30)
        funcOneMessage(mswk25007)
        funcCloseMessage("mess", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25014)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY")
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25015)
        funcOneMessage(mswk25016)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    end
elseif be:FLGisOn(397) == 1 and be:FLGisOn(398) == 0 then
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
    if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
        be:FLGset(398, 1)
        be:SYSctlDiskFolder("CLR", 0, 11, 9)
        -- Seventh reward: Fang Smasher alpha (weapon 115 in the item table); the talk calls it Blood Horn alpha, a
        -- slip of the original.
        be:SYSctlDeviceFolder("SET", 0, "weapon", 115, 75, 2)
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25000)
        funcOneMessage(mswk25001)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("mess")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ITEM_GET", 30)
        funcOneMessage(mswk25008)
        funcCloseMessage("mess", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25014)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY")
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25015)
        funcOneMessage(mswk25016)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    end
elseif be:FLGisOn(398) == 1 and be:FLGisOn(399) == 0 then
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
    if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
        be:FLGset(399, 1)
        be:SYSctlDiskFolder("CLR", 0, 11, 9)
        -- Eighth reward: Aegis Core beta.
        be:SYSctlDeviceFolder("SET", 0, "armor1", 4, 90, 3)
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25000)
        funcOneMessage(mswk25001)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("mess")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ITEM_GET", 30)
        funcOneMessage(mswk25009)
        funcCloseMessage("mess", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25014)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY")
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25015)
        funcOneMessage(mswk25016)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    end
elseif be:FLGisOn(399) == 1 and be:FLGisOn(400) == 0 then
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
    if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
        be:FLGset(400, 1)
        be:SYSctlDiskFolder("CLR", 0, 11, 9)
        -- Ninth reward: V EXP Board gamma, the only one from the table armor2.
        be:SYSctlDeviceFolder("SET", 0, "armor2", 32, 110, 0)
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25000)
        funcOneMessage(mswk25001)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("mess")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ITEM_GET", 30)
        funcOneMessage(mswk25010)
        funcCloseMessage("mess", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25014)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY")
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25015)
        funcOneMessage(mswk25016)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    end
elseif be:FLGisOn(400) == 1 and be:FLGisOn(401) == 0 then
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
    if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
        be:FLGset(401, 1)
        be:SYSctlDiskFolder("CLR", 0, 11, 9)
        -- Tenth reward: Onslaught epsilon.
        be:SYSctlDeviceFolder("SET", 0, "weapon", 49, 150, 3)
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25000)
        funcOneMessage(mswk25001)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("mess")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ITEM_GET", 30)
        funcOneMessage(mswk25011)
        funcCloseMessage("mess", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25014)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY")
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25015)
        funcOneMessage(mswk25016)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    end
elseif be:FLGisOn(401) == 1 and be:FLGisOn(402) == 0 then
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
    if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
        be:FLGset(402, 1)
        be:SYSctlDiskFolder("CLR", 0, 11, 9)
        -- Eleventh reward: Drill Bunker epsilon.
        be:SYSctlDeviceFolder("SET", 0, "weapon", 199, 200, 4)
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25000)
        funcOneMessage(mswk25001)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("mess")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ITEM_GET", 30)
        funcOneMessage(mswk25012)
        funcCloseMessage("mess", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25014)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY")
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25015)
        funcOneMessage(mswk25016)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    end
elseif be:FLGisOn(402) == 1 and be:FLGisOn(403) == 0 then
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
    if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
        -- Flag 403: the last reward is given. After that no branch fits and the script does nothing.
        be:FLGset(403, 1)
        be:SYSctlDiskFolder("CLR", 0, 11, 9)
        -- Twelfth and last reward: Vulture Core gamma.
        be:SYSctlDeviceFolder("SET", 0, "armor1", 8, 250, 4)
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25000)
        funcOneMessage(mswk25001)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("mess")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ITEM_GET", 30)
        funcOneMessage(mswk25013)
        funcCloseMessage("mess", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25014)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY")
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25015)
        funcOneMessage(mswk25016)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    end
end
