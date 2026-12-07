ls -l --time-style=full-iso parfit_check.log H++SignalParameterFits.root
echo "PARFIT lines:"; grep -c "!!! PARFIT" parfit_check.log
echo "REJECT lines:"; grep -c "!!! REJECT" parfit_check.log
echo "REJECT nonzero, all fits:"; grep "!!! REJECT" parfit_check.log | grep -vc "rejected=0"
echo "REJECT samples:"; grep "!!! REJECT" parfit_check.log | head -3 | cut -c1-140
echo "REJECT nonzero samples:"; grep "!!! REJECT" parfit_check.log | grep -v "rejected=0" | head -10 | cut -c1-140
echo "=== TAIL ==="; tail -3 parfit_check.log | cut -c1-200
