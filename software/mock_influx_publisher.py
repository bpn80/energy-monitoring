"""Publish clearly labelled simulated measurements to InfluxDB 2.x."""
import argparse, math, os, random, time
import requests
from dotenv import load_dotenv
load_dotenv()
p=argparse.ArgumentParser(); p.add_argument('--count',type=int,default=60); p.add_argument('--interval',type=float,default=2.0); a=p.parse_args()
base=os.getenv('INFLUX_URL','http://localhost:8086').rstrip('/')
org=os.getenv('INFLUX_ORG','YOUR_ORG'); bucket=os.getenv('INFLUX_BUCKET','energy_lab'); token=os.getenv('INFLUX_TOKEN','')
if not token: raise SystemExit('Set INFLUX_TOKEN in software/.env (copy .env.example); do not commit secrets.')
headers={'Authorization':f'Token {token}','Content-Type':'text/plain; charset=utf-8'}
for n in range(a.count):
    voltage=230+random.uniform(-2,2); current=max(0.05,0.35+0.12*math.sin(n/5)+random.uniform(-0.02,0.02)); power=voltage*current*0.92
    line=f'energy_lab,source=mock voltage={voltage:.2f},current={current:.3f},power={power:.2f},energy_kwh={(n*power*a.interval/3600000):.6f}'
    r=requests.post(f'{base}/api/v2/write',params={'org':org,'bucket':bucket,'precision':'s'},headers=headers,data=line,timeout=10)
    print(f'{n+1}: HTTP {r.status_code} | {line}')
    r.raise_for_status(); time.sleep(a.interval)
