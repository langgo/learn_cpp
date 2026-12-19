use std::sync::{Mutex,TryLockError};
fn main(){
    let queue = Mutex::new(Some(7));
    while let Some(job) = queue.lock().unwrap().take() {
        let busy = matches!(queue.try_lock(), Err(TryLockError::WouldBlock));
        println!("job={job} while let holds lock={busy}");
    }
    let queue = Mutex::new(Some(9));
    let job = queue.lock().unwrap().take().unwrap();
    println!("job={job} lock available={}", queue.try_lock().is_ok());
}
