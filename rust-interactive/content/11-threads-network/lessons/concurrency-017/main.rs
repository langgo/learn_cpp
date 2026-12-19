use std::sync::mpsc::{self, TrySendError};
fn main() {
    let (tx, rx) = mpsc::sync_channel(1);
    tx.send(10).unwrap();
    match tx.try_send(20) {
        Ok(()) => println!("第二条已入队"),
        Err(TrySendError::Full(value)) => {
            println!("已满 取回 {value}");
            println!("先取 {}", rx.recv().unwrap());
            tx.send(value).unwrap();
        }
        Err(TrySendError::Disconnected(_)) => panic!("接收端应存活"),
    }
    drop(tx);
    println!("剩余 {:?}", rx.iter().collect::<Vec<_>>());

    let (gone_tx, gone_rx) = mpsc::sync_channel(1);
    drop(gone_rx);
    match gone_tx.try_send(String::from("待处理请求")) {
        Err(TrySendError::Disconnected(value)) => println!("断开 取回 {value}"),
        Err(TrySendError::Full(_)) => panic!("接收端已断开，不能只报满缓冲"),
        Ok(()) => panic!("接收端已断开，消息不应发送成功"),
    }
}
