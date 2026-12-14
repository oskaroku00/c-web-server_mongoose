# IPV6

Option B: Standard Consumer Router (IPv6 Firewall Rule Only)

Most ISP routers (including standard Movistar, Digi, Orange, and Vodafone routers in Spain) do not allow port translation on IPv6—they only have an IPv6 Firewall / Pinholes menu.

    In your router's IPv6 Firewall settings, allow incoming TCP traffic to your Android device's global IPv6 address on ports 8081 and 8443.

    Caveat with Let's Encrypt: Automated Let's Encrypt HTTP-01 and TLS-ALPN-01 challenges strictly require reaching port 80 or 443. If your router only opens 8081/8443 without port translation, Caddy's automatic HTTP/TLS challenges will fail unless you use DNS-01 challenge (e.g., via Cloudflare DNS API) to issue your SSL certificate, and access your site via [https://yourdomain.com:8443](https://yourdomain.com:8443).

1. Android IPv6 Privacy & DNS Gotchas

Android uses IPv6 Privacy Extensions (RFC 4941), which causes two common issues for servers hosted on a phone:

    Temporary vs. Stable IPv6 Addresses:
    Run ip -6 addr show wlan0 in Termux. You will likely see multiple scope global IPv6 addresses:

        One marked temporary dynamic (changes every few hours for outbound browsing privacy).

        One marked mngtmpaddr or without temporary (your stable EUI-64 or SLAAC address derived from your network prefix).

        Use the non-temporary global IPv6 address in your router's firewall rules and your domain's AAAA DNS record.

    Dynamic ISP Prefixes (DDNS):
    If your ISP changes your IPv6 prefix when your router reboots, your AAAA record will break. Run a Dynamic DNS updater script in Termux (updating Cloudflare, DuckDNS, or Dynv6 via curl) to keep your AAAA record synced to your phone's current global IPv6 address.

    Update Mongoose X-Real-IP Buffer Size:
    If your Mongoose C code reads X-Real-IP into a fixed char ip[16] buffer sized for IPv4 (255.255.255.255), incoming IPv6 addresses (up to 45 characters, e.g., 2001:0db8:85a3:0000:0000:8a2e:0370:7334) will truncate or overflow. Ensure your C buffer uses INET6_ADDRSTRLEN (46 bytes).
# generate openssl self signed certificate for testing
```
openssl req -x509 -newkey ec -pkeyopt ec_paramgen_curve:prime256v1 \
  -keyout key.pem -out cert.pem -sha256 -days 365 -nodes \
  -subj "/CN=localhost"
```
## Test server
curl -k https://localhost:8080

# mongoose-web-server

a web server written on C using the mongoose http library.

## support matrix

this project has been tested on following systems

- Linux (x86_64, i386, aarch64, armhf, riscv64, mips64el, ppc64le, sh4, alpha, m68k)
- Windows (x86_64, i386)
- FreeBSD (x86_64, aarch64)

## building
unix:
```sh
make
```

msvc (windows):
```cmd
msbuild
```

## running
unix:
```sh
make run
```

msvc (windows):
```cmd
msbuild /t:Run
```

## testing
unix:
```sh
make test
```

windows (msvc): test suite on windows not supported at this time.

## license
Copyright (c) 2024 Hakan Candar All rights reserved.

This source code is licensed under the GNU General Public License V2 found in the LICENSE file in the root directory of this source tree.
# c-web-server_mongoose
