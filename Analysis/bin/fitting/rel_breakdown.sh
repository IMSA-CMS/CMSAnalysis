awk 'NR==FNR{k=$0; sub(/^REL [^ ]+ /,"",k); a[k]=$2; next} {k=$0; sub(/^REL [^ ]+ /,"",k); print $2, a[k], k}' "rel_H++SignalParameterFits_before_offset.root.txt" "rel_H++SignalParameterFits.root.txt" > rel_cmp.txt
echo "columns: current_maxrel original_maxrel name"
echo "=== by parameter: count >30% (current / original) of 14 ==="
awk '{k=$0; sub(/.*parameter /,"",k); if($1>0.3)c[k]++; if($2>0.3)o[k]++; s[k]=1} END{for(p in s)print p, c[p]+0, o[p]+0}' rel_cmp.txt
echo "=== by projection: count >30% (current / original) ==="
awk '{p=$0; sub(/.*Projection - /,"",p); p=substr(p,1,1); if($1>0.3)c[p]++; if($2>0.3)o[p]++; s[p]=1} END{for(p in s)print p, c[p]+0, o[p]+0}' rel_cmp.txt
echo "=== by channel: count >30% (current / original) ==="
awk '{ch=$0; sub(/.*Channel - /,"",ch); sub(/ \|.*/,"",ch); if($1>0.3)c[ch]++; if($2>0.3)o[ch]++; s[ch]=1} END{for(p in s)print p, c[p]+0, o[p]+0}' rel_cmp.txt
echo "=== graphs under 30% in the current fit ==="
awk '$1<=0.3' rel_cmp.txt | cut -c1-120
