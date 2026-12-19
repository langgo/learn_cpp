use std::sync::Mutex;
fn main() {
    let mutex = Mutex::new(String::from("value"));
    {
        let mut guard = mutex.lock().unwrap();
        guard.push('!');
    }
    let inner = mutex.into_inner().unwrap();
    println!("inner={inner}");
}
