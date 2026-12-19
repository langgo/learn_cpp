use std::{panic,thread};
fn main(){
    let numeric = thread::spawn(|| {
        panic::panic_any(9_u8);
    }).join().unwrap_err();
    let message = thread::spawn(|| {
        panic!("invalid state");
    }).join().unwrap_err();

    for payload in [numeric, message] {
        let code = payload.downcast::<u8>().ok().map(|value| *value);
        println!("panic_code={code:?}");
    }
}
