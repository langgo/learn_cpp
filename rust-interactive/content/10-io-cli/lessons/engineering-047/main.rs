mod managed;
use std::env::{self, VarError};
use std::process::Command;

const BUILT_FOR: &str = env!("CARGO_PKG_NAME");

fn main() {
    let mode = env::args().nth(1);
    if mode.as_deref() == Some("build-env") {
        let runtime = env::var("CARGO_PKG_NAME").unwrap();
        println!("compile={BUILT_FOR} runtime={runtime}");
        return;
    }
    if mode.as_deref() == Some("child") {
        match env::var("LESSON_VALUE") {
            Ok(value) => println!("value={value}"),
            Err(VarError::NotPresent) => println!("missing"),
            Err(VarError::NotUnicode(_)) => println!("nonunicode"),
        }
        return;
    }
    let exe = env::current_exe().unwrap();
    for present in [false, true] {
        let mut command = Command::new(&exe);
        command.arg("child").env_remove("LESSON_VALUE");
        if present { command.env("LESSON_VALUE", "yes"); }
        let output = managed::invoke(&mut command).unwrap();
        assert!(output.status.success());
        print!("{}", String::from_utf8(output.stdout).unwrap());
    }
    #[cfg(unix)] {
        use std::os::unix::ffi::OsStringExt;
        let output = managed::invoke(Command::new(&exe).arg("child").env("LESSON_VALUE", std::ffi::OsString::from_vec(vec![0xff]))).unwrap();
        assert!(output.status.success());
        print!("{}", String::from_utf8(output.stdout).unwrap());
    }
    let output = managed::invoke(Command::new(exe).arg("build-env").env("CARGO_PKG_NAME", "runtime-label")).unwrap();
    assert!(output.status.success());
    print!("{}", String::from_utf8(output.stdout).unwrap());
}
