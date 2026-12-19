use std::sync::Mutex;

static COUNT: Mutex<i32> = Mutex::new(0);

fn main() {
    std::thread::scope(|scope| {
        for _ in 0..2 {
            scope.spawn(|| {
                let mut guard = COUNT.lock().unwrap();
                *guard += 1;
            });
        }
    });
    println!("count={}", *COUNT.lock().unwrap());
}
