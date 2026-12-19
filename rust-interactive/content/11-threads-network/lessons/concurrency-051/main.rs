use std::collections::VecDeque;
use std::sync::{Arc, Condvar, Mutex};
use std::thread;
use std::time::Duration;

fn main() {
    let pair = Arc::new((Mutex::new(VecDeque::<u32>::new()), Condvar::new()));

    // 无等待者时的通知不保存。
    {
        let (lock, cv) = &*pair;
        let q = lock.lock().unwrap();
        cv.notify_one();
        let (q, timeout) = cv.wait_timeout_while(q, Duration::from_millis(20), |q| q.is_empty()).unwrap();
        println!("early_timed_out={} empty={}", timeout.timed_out(), q.is_empty());
    }

    // 另一线程在同一锁内更新队列。
    {
        let shared = Arc::clone(&pair);
        let handle = thread::spawn(move || {
            let (lock, cv) = &*shared;
            let mut q = lock.lock().unwrap();
            q.push_back(7);
            cv.notify_one();
        });
        let (lock, cv) = &*pair;
        let q = lock.lock().unwrap();
        let mut q = cv.wait_while(q, |q| q.is_empty()).unwrap();
        println!("wait_while={:?}", q.pop_front());
        drop(q);
        handle.join().unwrap();
    }

    // 谓词等待处理伪唤醒与剩余时间。
    {
        let (lock, cv) = &*pair;
        let q = lock.lock().unwrap();
        let (q, timeout) = cv.wait_timeout_while(q, Duration::from_millis(10), |q| q.is_empty()).unwrap();
        println!("timed_out={} empty={}", timeout.timed_out(), q.is_empty());
    }
}
