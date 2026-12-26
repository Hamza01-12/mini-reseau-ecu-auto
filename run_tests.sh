#!/bin/bash
set -e
cd uds
python3 uds_dashboard.py &
sleep 1
python3 -m pytest test_uds_pytest.py -v
kill %1
