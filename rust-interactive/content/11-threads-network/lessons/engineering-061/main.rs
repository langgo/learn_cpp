use std::{io::{self,Read,Write},net::{Shutdown,TcpListener,TcpStream},sync::{Arc,atomic::{AtomicBool,Ordering}},thread,time::{Duration,Instant}};
fn exchange()->io::Result<(String,String)>{
    let listener=TcpListener::bind(("127.0.0.1",0))?;let address=listener.local_addr()?;listener.set_nonblocking(true)?;
    let stop=Arc::new(AtomicBool::new(false));let stopped=Arc::clone(&stop);
    let server=thread::spawn(move||->io::Result<String>{
        let start=Instant::now();
        let mut peer=loop{
            match listener.accept(){
                Ok((peer,_))=>break peer,
                Err(e) if e.kind()==io::ErrorKind::WouldBlock && !stopped.load(Ordering::Relaxed) && start.elapsed()<Duration::from_millis(750)=>thread::sleep(Duration::from_millis(1)),
                Err(e) if e.kind()==io::ErrorKind::WouldBlock=>return Err(io::ErrorKind::TimedOut.into()),
                Err(e)=>return Err(e),
            }
        };
        peer.set_read_timeout(Some(Duration::from_millis(500)))?;peer.set_write_timeout(Some(Duration::from_millis(500)))?;
        let mut request=String::new();peer.read_to_string(&mut request)?;
        peer.write_all(format!("ok:{request}").as_bytes())?;Ok(request)
    });
    let client=(||->io::Result<String>{
        let mut connection=TcpStream::connect_timeout(&address,Duration::from_millis(500))?;
        connection.set_read_timeout(Some(Duration::from_millis(500)))?;connection.set_write_timeout(Some(Duration::from_millis(500)))?;
        connection.write_all(b"ping")?;
        connection.shutdown(Shutdown::Write)?;
        let mut reply=String::new();connection.read_to_string(&mut reply)?;Ok(reply)
    })();
    stop.store(true,Ordering::Relaxed);
    let joined=server.join();
    let request=joined.map_err(|_|io::Error::other("server panicked"))??;
    Ok((request,client?))
}
fn main()->io::Result<()>{let (request,reply)=exchange()?;println!("request={request} reply={reply}");Ok(())}
