use std::sync::Mutex;
fn main(){
    let value=Mutex::new(5);
    let guard = value.lock().unwrap();
    let observed = std::thread::scope(|scope| scope.spawn(|| *guard).join().unwrap());
    println!("共享守卫 {observed}");
}
