use std::{sync::Arc,thread};
fn main(){
    let data=Arc::new(vec![10,20]);
    let handles:Vec<_>=(0..2).map(|_|{let shared=Arc::clone(&data);thread::spawn(move||shared.len())}).collect();
    let results:Vec<_>=handles.into_iter().map(|handle|handle.join()).collect();
    let total:usize=results.into_iter().map(|result|result.expect("worker failed after all joins")).sum();
    println!("total={total} owners={}",Arc::strong_count(&data));
}
