use std::{sync::{Arc,Weak},thread};
struct Registry{name:&'static str,probe:Weak<Registry>}
fn main(){
    let registry=Arc::new_cyclic(|probe|{println!("during={}",probe.upgrade().is_some());Registry{name:"jobs",probe:probe.clone()}});
    let probe=registry.probe.clone();let worker_probe=probe.clone();
    let observed=thread::spawn(move||worker_probe.upgrade().map(|owner|owner.name)).join().unwrap();
    println!("after={observed:?}");drop(registry);println!("released={}",probe.upgrade().is_some());
}
