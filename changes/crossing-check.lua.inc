
        -- (HellForge port, hf3, the player: "the sentry still kills me the moment I run into its line of fire") you
        -- had no margin and no look-ahead (a teammate gets 0.1 m and 0.2 s, a SEAF soldier 0.3 m and 0.3 s), so a
        -- sentry held fire only once you already stood in its line. Now you get ME_SAFE.margin round you and, while you
        -- move, a second body where you will be ME_SAFE.lead s from now
        body_add(out, me, ME_SAFE.margin, false)
        local v = me.vel
        if v and v[1] * v[1] + v[2] * v[2] > 1 then
          body_add(out, { me[1] + v[1] * ME_SAFE.lead, me[2] + v[2] * ME_SAFE.lead, me[3] + v[3] * ME_SAFE.lead }, ME_SAFE.margin, false)
          out[#out].lead = true
        end
     