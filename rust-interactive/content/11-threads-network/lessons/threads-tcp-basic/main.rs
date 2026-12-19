use std::{io::{self,Read,Write},net::{TcpListener,TcpStream},time::Duration};
fn main()->io::Result<()>{
    let listener=TcpListener::bind(("127.0.0.1",0))?;let address=listener.local_addr()?;
    let mut client=TcpStream::connect_timeout(&address,Duration::from_millis(500))?;
    let (mut peer,_)=listener.accept()?;
    client.set_write_timeout(Some(Duration::from_millis(500)))?;
    peer.set_read_timeout(Some(Duration::from_millis(500)))?;
    client.write_all(b"ping")?;let mut request=[0;4];peer.read_exact(&mut request)?;
    println!("request={}",std::str::from_utf8(&request).unwrap());Ok(())
}
