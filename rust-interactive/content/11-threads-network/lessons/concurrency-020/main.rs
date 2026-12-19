use std::sync::Mutex;
fn main() {
    let value = Mutex::new(2);
    {
        let mut guard = value.lock().unwrap();
        *guard += 3;
        println!("持锁值 {}", *guard);
    }
    println!("重取值 {}", *value.lock().unwrap());
}
