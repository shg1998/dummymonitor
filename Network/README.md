# AlvandMonitor Network

**Ip Address static (eth0)**<br />
1.Open interface file `sudo nano /etc/network/interfaces` <br />
2.Look for
```
auto eth0
iface eth0 inet dhcp
```

3.Replace the above commands with

```
auto eth0
iface eth0 inet static
address 192.168.4.102
netmask 255.255.255.0
network 192.168.4.0
broadcast 192.168.4.255
gateway 192.168.4.10
```

4.Then enter

`sudo ifdown eth0; sudo ifup eth0`



**UDP packet sample** <br />
`"4DBB294D0104C0A804660206E45F01BB082103054245443031040100FF"` <br />
Header+IP+MAC+BED Number+End <br />
Header -> "4DBB294D" <br />
IP(code+Len+192.168.4.102) -> "0104C0A80466" <br />
MAC(code+Len+E4:5F:01:BB:08:21) -> "0206E45F01BB0821" <br />
BED(code+Len+'BED01') -> "03054245443031 <br />
End -> "040100FF" <br />


**TCP packet sample** <br />






