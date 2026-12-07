grep "!!! PARFIT" parfit_check.log > parfit_lines.txt
echo "total fits:"; wc -l < parfit_lines.txt
echo "valid=0:"; grep -c "valid=0" parfit_lines.txt
grep -v " Up parameter \| Down parameter " parfit_lines.txt > parfit_nominal.txt
echo "nominal fits:"; wc -l < parfit_nominal.txt
for f in parfit_nominal.txt parfit_lines.txt; do
  echo "=== $f ==="
  sed -E 's/.*bestChi2=([^ ]+) points=([0-9]+) shift=([^ ]+) expo=([^ ]+).*/\1 \2 \3 \4/' $f | awk '
    {n++; if($1>1000)a++; if($1>1e6)b++; if($3>-0.001)c++; if($3<-9999)d++; if($4>29.9||$4<-29.9)e++}
    END{print "n="n" chi2>1e3="a+0" chi2>1e6="b+0" shift pinned near 0="c+0" shift pinned at -10000="d+0" expo pinned at +-30="e+0}'
done
echo "=== worst 15 nominal by chi2 ==="
sed -E 's/!!! PARFIT (.*) valid=[01] bestChi2=([^ ]+) points=([0-9]+) shift=([^ ]+) expo=([^ ]+).*/\2 | \1 | shift=\4 expo=\5/' parfit_nominal.txt | sort -g -r | head -15
