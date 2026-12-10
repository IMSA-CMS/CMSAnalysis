for f in H++SignalParameterFits_before_offset.root H++SignalParameterFits_norm_offset.root H++SignalParameterFits_before_floor.root H++SignalParameterFits.root; do
  root -b -q "compare_fits.C(\"$f\")" 2>&1 | grep "^GOOD" > good_$f.txt
  echo "=== $f ==="
  awk '{s+=$2; n++; if($2>=9)g++} END{print "graphs="n" points within 10%="s" of "n*11" graphs with 9+ of 11 good="g+0}' good_$f.txt
done
