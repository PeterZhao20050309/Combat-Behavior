  -- (HellForge port, hf5) HellForge runs this very build, but a mod there may make room for more entities (Hell
  -- Forge Difficulty does): the entity records then move, inside or outside their manager, and every game instruction
  -- that addresses them is rewritten. The release's fixed offset then read stale rows - your Helldiver not among them,
  -- so "helldiver is not ours" and no safety for you, no dog. HellForge's docs (modding/hooks.md, "Fields a mod moved"):
  -- the records' offset from the manager is 8 times the signed 4 bytes at game.dll+0xFD9DDE (0xF32F18 in the game).
  -- Read only on this build (the address means nothing in another), and taken only when it is a sane offset
  if L == KNOWN then
    local raw = read(gbase + 0xFD9DDE, 4)
    local off = raw and si32(raw, 0) * 8
    if off and off ~= 0 and math.abs(off) < 0x10000000 then
      if off ~= L.owner_rows then
        note(string.format('entity records: moved by a mod (offset %d, the game\'s is %d) - following them', off, L.owner_rows))
      end
      A.owner_rows = off
    else
      note('entity records: their current offset could not be read, using the game\'s')
    end
  end
