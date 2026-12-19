use std::{sync::{mpsc,OnceLock},thread,time::Duration};
fn main(){
    let config=OnceLock::new();
    thread::scope(|scope|{
        let (done,completion)=mpsc::channel();
        let config=&config;
        let worker=scope.spawn(move ||{let result=config.set(String::from("port=7"));done.send(result.is_ok()).expect("completion receiver");});
        let result=completion.recv_timeout(Duration::from_millis(500));
        let joined=worker.join();
        assert!(joined.is_ok(),"initializer panicked");assert_eq!(result.expect("bounded completion"),true);
        println!("published={}",config.wait());
    });
    let returned=config.set(String::from("port=8")).unwrap_err();
    println!("kept={} returned={returned}",config.get().unwrap());
}
