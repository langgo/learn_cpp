use std::{rc::Rc, thread};
fn require_send<T: Send>(value: T) -> T { value }

fn main() {
    let text = String::from("任务");
    let payload = text;
    let value = require_send(payload);
    let bytes = thread::spawn(move || value.len()).join().unwrap();
    let local = Rc::new(1);
    println!("字节 {bytes} 本地 {}", *local);

}
