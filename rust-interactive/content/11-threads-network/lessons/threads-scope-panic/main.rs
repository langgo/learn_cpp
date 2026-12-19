use std::thread;
fn main(){
    let propagated = std::panic::catch_unwind(|| {
        thread::scope(|scope| {
            scope.spawn(|| panic!("worker failed"));
        });
    });
    println!("scope panic={}", propagated.is_err());

    let worker_failed = thread::scope(|scope| {
        let handle = scope.spawn(|| panic!("handled worker failure"));
        handle.join().is_err()
    });
    println!("join returned Err={worker_failed}");
}
