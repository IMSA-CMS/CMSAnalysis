for f in H++SignalParameterFits_before_offset.root H++SignalParameterFits_norm_offset.root H++SignalParameterFits_before_floor.root H++SignalParameterFits.root; do
  root -b -q "compare_fits.C(\"$f\")" 2>&1 | grep "^REL" > rel_$f.txt
  echo "=== $f ==="
  grep -vc "nofit" rel_$f.txt
  grep -v nofit rel_$f.txt | awk '{n++; if($2>0.1)a++; if($2>0.3)b++; if($2>1)c++} END{print "n="n" maxrel>10%="a+0" >30%="b+0" >100%="c+0}'
  grep -c nofit rel_$f.txt
done
