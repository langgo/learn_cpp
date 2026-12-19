use std::sync::mpsc;
fn main() {
    let (tx, rx) = mpsc::channel();
    let close = true;
    if close { drop(rx); }
    match tx.send(String::from("未保存")) {
        Ok(()) => println!("发送成功"),
        Err(error) => println!("取回 {}", error.0),
    }
}
