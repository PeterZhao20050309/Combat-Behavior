count = math.min(u32(pp, 0), 4)
  local me, why, seen = nil, 'no helldiver yet', {}
  for slot = 0, count - 1 do
    local avatar = u32(rd(players + 936 + 32 * slot, 4, 'avatar'), 0)
    local row
    if avatar ~= 32767 then
      local e = map_lookup(owners + A.owner_index, avatar, 1048576)
      if e then
        need(e < 262144, 'owner index')
        row = rd(owners + A.owner_rows + e * 24, 24, 'owner entity')
      end
    end
    seen[#seen + 1] = string.format('slot %d avatar %d %s', slot, avatar,
      row and ((is_local(row) and 'ours' or ('not ours, flags ' .. bit.band(row:byte(21), 3))) ..
        (row:sub(1, 8) == AVATAR_TYPE and ', a Helldiver' or (', type ' .. (row:sub(1, 8):gsub('.', function(c) return string.format('%02x', c:byte()) end))))) or 'no row')
    if row then
      if is_local(row) then me = row; break end
      why = 'helldiver is not ours'
    end
  end
  -- (HellForge port, hf2) the slot's network id led to a row this machine is not in charge of ("slot 0 avatar 348 not
  -- ours, flags 0") while the sentries the same player placed read as ours: HellForge numbers the session's network
  -- ids its own way, so the id no longer names the Helldiver's row. Then the owner table is searched for the
  -- Helldiver itself: a Helldiver row this machine is in charge of (there is one per machine), or in a one-player
  -- session the only Helldiver with a live unit.
  local how = me and 'slot'
  if not me and why == 'helldiver is not ours' then
    local rows = read(owners + A.owner_rows, OWNER_ROWS * 24)
    local mine, alive, at = {}, {}, 1
    while rows do
      local p = rows:find(AVATAR_TYPE, at, true)
      if not p then break end
      if (p - 1) % 24 == 0 then
        local row = rows:sub(p, p + 23)
        local unit = u32(row, 12)
        if unit ~= 0 and unit ~= 4294967295 then
          alive[#alive + 1] = row
          if is_local(row) then mine[#mine + 1] = row end
        end
        if #seen < 12 then
          seen[#seen + 1] = string.format('row %d flags %d unit %d owner %d', (p - 1) / 24, bit.band(row:byte(21), 3), unit, u32(row, 8))
        end
      end
      at = p + 1
    end
    seen[#seen + 1] = string.format('owner table: %d Helldiver row(s), %d ours', #alive, #mine)
    if #mine == 1 then me, how = mine[1], 'the Helldiver row in our charge'
    elseif #mine == 0 and count == 1 and #alive == 1 then me, how = alive[1], 'the only Helldiver (one-player session)' end
  end
  -- (HellForge port, hf3) hf2's log: "slot 0 avatar 720 not ours, flags 0" and not one Helldiver row in the owner
  -- table, while the sentries (found through the AI targeting list) read fine: under HellForge the owner table the
  -- release reads no longer holds the Helldivers. The targeting list does (enemies aim at Helldivers), so the
  -- Helldiver this machine is in charge of is looked for there, the way the sentries are found.
  if not me and why == 'helldiver is not ours' then
    local targeting = global('targeting')
    local reg = rd(targeting + 308, 84, 'targeting registry')
    local ta = u32(reg, 12)
    need(ta <= 8192, 'targeting registry')
    local ptrs = ta > 0 and rd(rptr(targeting + 360, 'targeting entities'), 8 * ta, 'targeting entities') or ''
    local mine, all = {}, 0
    for i = 0, ta - 1 do
      local p = ptr_of(ptrs, i * 8)
      local e = p and read(p, 24)
      if e and e:sub(1, 8) == AVATAR_TYPE then
        all = all + 1
        if is_local(e) then mine[#mine + 1] = e end
        if all <= 4 then
          seen[#seen + 1] = string.format('targeting %d: Helldiver id %d unit %d flags %d', i, u32(e, 8), u32(e, 12), bit.band(e:byte(21), 3))
        end
      end
    end
    seen[#seen + 1] = string.format('targeting list: %d entries, %d Helldiver(s), %d ours', ta, all, #mine)
    if #mine == 1 then me, how = mine[1], 'the Helldiver in our charge on the targeting list' end
  end
  -- (one line when it first fails and one when it first works: the first look can come before you have landed)
  if me and not team.slots_ok then
    team.slots_ok = true
    note('players: ' .. team.players .. '; ' .. table.concat(seen, '; ') .. '; found by ' .. how)
  elseif not me and why == 'helldiver is not ours' and not team.slots_failed then
    team.slots_failed = true
    note('players: ' .. team.players .. '; ' .. table.concat(seen, '; ') .. ' (none is ours)')
  end
  if not me then return nil, why