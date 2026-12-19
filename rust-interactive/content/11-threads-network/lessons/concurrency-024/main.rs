use std::{sync::Mutex, thread};
fn main() {
    let a = Mutex::new(0);
    let b = Mutex::new(0);
    let ordered = true;
    if ordered {
        thread::scope(|scope| {
            for _ in 0..2 {
                let (a, b) = (&a, &b);
                scope.spawn(move || {
                    let mut first = a.lock().unwrap();
                    let mut second = b.lock().unwrap();
                    *first += 1; *second += 1;
                });
            }
        });
        println!("完成 {} {}", *a.lock().unwrap(), *b.lock().unwrap());
    } else {
        let held_a = a.lock().unwrap();
        let held_b = b.lock().unwrap();
        println!("A被占用 {} B被占用 {}", a.try_lock().is_err(), b.try_lock().is_err());
        drop((held_a, held_b));
    }
}
