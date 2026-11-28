    -- (HellForge port, hf3) your velocity, smoothed over the last frames, for your look-ahead body
    if me and not me.vehicle then
      local dt = ME_SAFE.t and (t - ME_SAFE.t)
      if dt and dt > 0.004 and dt < 0.5 then
        local vx, vy, vz = (me[1] - ME_SAFE.p[1]) / dt, (me[2] - ME_SAFE.p[2]) / dt, (me[3] - ME_SAFE.p[3]) / dt
        local o = ME_SAFE.v
        ME_SAFE.v = o and { o[1] * 0.5 + vx * 0.5, o[2] * 0.5 + vy * 0.5, o[3] * 0.5 + vz * 0.5 } or { vx, vy, vz }
        ME_SAFE.p, ME_SAFE.t = { me[1], me[2], me[3] }, t
      elseif not dt or dt >= 0.5 then
        ME_SAFE.v, ME_SAFE.p, ME_SAFE.t = nil, { me[1], me[2], me[3] }, t
      end
      local v = ME_SAFE.v
      if v and v[1] * v[1] + v[2] * v[2] < 100 then me.vel = v end   -- (no look-ahead from a jump: over 10 m/s)
    elseif not me then ME_SAFE.v, ME_SAFE.p, ME_SAFE.t = nil, nil, nil end
