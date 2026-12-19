use std::{io, net::UdpSocket, time::Duration};
fn main() -> io::Result<()> {
    let receiver = UdpSocket::bind("127.0.0.1:0")?;
    let sender = UdpSocket::bind("127.0.0.1:0")?;
    receiver.set_read_timeout(Some(Duration::from_millis(500)))?;
    let destination = receiver.local_addr()?;
    let empty: &[u8] = b"";
    let messages: [&[u8]; 4] = [b"up", b"down", empty, b"next"];
    for message in messages {
        let sent=sender.send_to(message,destination)?;
        if sent!=message.len(){return Err(io::Error::other("datagram not fully sent"));}
        let mut buffer = [0_u8; 16];
        let (count, _origin) = receiver.recv_from(&mut buffer)?;
        println!("count={count} bytes={:?}", &buffer[..count]);
    }
    Ok(())
}
