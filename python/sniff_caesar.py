# Contenido para sniff_caesar.py
from scapy.all import sniff, TCP, Raw
import sys

def caesar_decrypt(payload: bytes) -> str:
    if not payload or len(payload) < 2:
        return ""
    
    shift = payload[0] % 26
    ciphertext = payload[1:].decode('utf-8', errors='ignore')
    
    inv_shift = (26 - shift) % 26
    inv_shift_digit = (10 - (shift % 10)) % 10
    
    out = []
    for ch in ciphertext:
        if 'a' <= ch <= 'z':
            base = ord('a')
            out.append(chr((ord(ch) - base + inv_shift) % 26 + base))
        elif 'A' <= ch <= 'Z':
            base = ord('A')
            out.append(chr((ord(ch) - base + inv_shift) % 26 + base))
        elif '0' <= ch <= '9':
            base = ord('0')
            out.append(chr((ord(ch) - base + inv_shift_digit) % 10 + base))
        else:
            out.append(ch)
            
    return "".join(out)

def handle_packet(pkt):
    if pkt.haslayer(TCP) and pkt.haslayer(Raw):
        payload = bytes(pkt[Raw].load)
        try:
            plain_text = caesar_decrypt(payload)
            if plain_text:
                print(f"[+] Paquete capturado: {pkt.summary()}")
                print(f"    └─ Mensaje descifrado: {plain_text}")
        except Exception as e:
            print(f"[!] Error al decodificar: {e}")

if __name__ == "__main__":
    if len(sys.argv) > 1:
        iface = sys.argv[1]
    else:
        # Reemplaza con tu interfaz por defecto si es necesario
        iface = "wlp0s20f3" 

    bpf_filter = "tcp port 3333"
    print(f"[*] Escuchando en la interfaz '{iface}' con el filtro '{bpf_filter}'...")
    sniff(iface=iface, filter=bpf_filter, prn=handle_packet, store=False)