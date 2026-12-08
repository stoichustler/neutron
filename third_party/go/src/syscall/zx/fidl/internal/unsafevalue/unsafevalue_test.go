// Copyright 2020 The Go Authors. All rights reserved.
// Use of this source code is governed by a BSD-style
// license that can be found in the LICENSE file.

package unsafevalue_test

import (
	"reflect"
	"syscall/zx/fidl/internal/unsafevalue"
	"testing"
	"unsafe"
)

// We assume that the interface is two pointers (type, data).
// We also assume that reflect.Type contains the runtime type in the data field.
func TestAssumptionInterfaceAndTypeLayout(t *testing.T) {
	var x int64
	var y interface{} = &x

	type interfaceLayout struct {
		typ  *int64
		data *int64
	}

	if (*interfaceLayout)((unsafe.Pointer)(&y)).data != &x {
		t.Errorf("data pointer doesn't match")
	}

	rtype := (*interfaceLayout)((unsafe.Pointer)(&y)).typ

	rt := reflect.TypeOf(&x)
	rtypeFromReflect := (*interfaceLayout)((unsafe.Pointer)(&rt)).data

	if rtype != rtypeFromReflect {
		t.Errorf("type pointer doesn't match")
	}
}

func TestValueOfPointerInput(t *testing.T) {
	var x int32
	if got, want := (*int32)(unsafe.Pointer(unsafevalue.ValueOf(&x).UnsafeAddr())), &x; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestValueOfValueInput(t *testing.T) {
	var x int32 = 2
	if got, want := *(*int32)(unsafe.Pointer(unsafevalue.ValueOf(x).UnsafeAddr())), x; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestValueOfNilInput(t *testing.T) {
	if got, want := unsafevalue.ValueOf(nil).UnsafeAddr(), uintptr(0); got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestBool(t *testing.T) {
	x := true
	if got, want := unsafevalue.ValueOf(&x).Bool(), x; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestInt8(t *testing.T) {
	var x int8 = 2
	if got, want := unsafevalue.ValueOf(&x).Int8(), x; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestInt16(t *testing.T) {
	var x int16 = 2
	if got, want := unsafevalue.ValueOf(&x).Int16(), x; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestInt32(t *testing.T) {
	var x int32 = 2
	if got, want := unsafevalue.ValueOf(&x).Int32(), x; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestInt64(t *testing.T) {
	var x int64 = 2
	if got, want := unsafevalue.ValueOf(&x).Int64(), x; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestUint8(t *testing.T) {
	var x uint8 = 2
	if got, want := unsafevalue.ValueOf(&x).Uint8(), x; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestUint16(t *testing.T) {
	var x uint16 = 2
	if got, want := unsafevalue.ValueOf(&x).Uint16(), x; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestUint32(t *testing.T) {
	var x uint32 = 2
	if got, want := unsafevalue.ValueOf(&x).Uint32(), x; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestUint64(t *testing.T) {
	var x uint64 = 2
	if got, want := unsafevalue.ValueOf(&x).Uint64(), x; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestFloat32(t *testing.T) {
	var x float32 = 2.0
	if got, want := unsafevalue.ValueOf(&x).Float32(), x; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestFloat64(t *testing.T) {
	var x float64 = 2.0
	if got, want := unsafevalue.ValueOf(&x).Float64(), x; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestString(t *testing.T) {
	x := "abcd"
	if got, want := unsafevalue.ValueOf(&x).String(), x; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestBytes(t *testing.T) {
	x := []byte{1, 2, 3}
	if got, want := unsafevalue.ValueOf(&x).Bytes(), x; !reflect.DeepEqual(got, want) {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestSetBool(t *testing.T) {
	x := true
	newval := false
	unsafevalue.ValueOf(&x).SetBool(newval)
	if got, want := x, newval; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestSetInt8(t *testing.T) {
	var x int8 = 2
	var newval int8 = 5
	unsafevalue.ValueOf(&x).SetInt8(newval)
	if got, want := x, newval; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestSetInt16(t *testing.T) {
	var x int16 = 2
	var newval int16 = 5
	unsafevalue.ValueOf(&x).SetInt16(newval)
	if got, want := x, newval; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestSetInt32(t *testing.T) {
	var x int32 = 2
	var newval int32 = 5
	unsafevalue.ValueOf(&x).SetInt32(newval)
	if got, want := x, newval; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestSetInt64(t *testing.T) {
	var x int64 = 2
	var newval int64 = 5
	unsafevalue.ValueOf(&x).SetInt64(newval)
	if got, want := x, newval; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestSetUint8(t *testing.T) {
	var x uint8 = 2
	var newval uint8 = 5
	unsafevalue.ValueOf(&x).SetUint8(newval)
	if got, want := x, newval; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestSetUint16(t *testing.T) {
	var x uint16 = 2
	var newval uint16 = 5
	unsafevalue.ValueOf(&x).SetUint16(newval)
	if got, want := x, newval; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestSetUint32(t *testing.T) {
	var x uint32 = 2
	var newval uint32 = 5
	unsafevalue.ValueOf(&x).SetUint32(newval)
	if got, want := x, newval; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestSetUint64(t *testing.T) {
	var x uint64 = 2
	var newval uint64 = 5
	unsafevalue.ValueOf(&x).SetUint64(newval)
	if got, want := x, newval; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestSetFloat32(t *testing.T) {
	var x float32 = 2.0
	var newval float32 = 5.0
	unsafevalue.ValueOf(&x).SetFloat32(newval)
	if got, want := x, newval; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestSetFloat64(t *testing.T) {
	var x float64 = 2.0
	var newval float64 = 5.0
	unsafevalue.ValueOf(&x).SetFloat64(newval)
	if got, want := x, newval; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestSetString(t *testing.T) {
	x := "abcd"
	newval := "xyz"
	unsafevalue.ValueOf(&x).SetString(newval)
	if got, want := x, newval; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestSetBytes(t *testing.T) {
	x := []byte{1, 2, 3}
	newval := []byte{100, 101}
	unsafevalue.ValueOf(&x).SetBytes(newval)
	if got, want := x, newval; !reflect.DeepEqual(got, want) {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestNilSliceLen(t *testing.T) {
	var x []int32
	if got, want := unsafevalue.ValueOf(&x).SliceLen(), 0; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestNilSliceCap(t *testing.T) {
	var x []int32
	if got, want := unsafevalue.ValueOf(&x).SliceCap(), 0; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestNilSliceSetMakeSlice(t *testing.T) {
	var x []int32
	unsafevalue.ValueOf(&x).SliceSetMakeSlice(reflect.TypeOf(x).Elem(), 1, 2)
	if got, want := len(x), 1; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
	if got, want := cap(x), 2; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
	if got, want := x[0], int32(0); got != want {
		t.Errorf("got %v, want %v", got, want)
	}
	x = append(x, 1)
	if got, want := len(x), 2; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
	if got, want := cap(x), 2; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
	if got, want := x[1], int32(1); got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestSliceLen(t *testing.T) {
	x := make([]int32, 3, 5)
	if got, want := unsafevalue.ValueOf(&x).SliceLen(), 3; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestSliceCap(t *testing.T) {
	x := make([]int32, 3, 5)
	if got, want := unsafevalue.ValueOf(&x).SliceCap(), 5; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestSliceIndex(t *testing.T) {
	x := []int32{1, 2, 3}
	if got, want := unsafevalue.ValueOf(&x).SliceIndex(4, 0).Int32(), x[0]; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
	if got, want := unsafevalue.ValueOf(&x).SliceIndex(4, 1).Int32(), x[1]; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
	if got, want := unsafevalue.ValueOf(&x).SliceIndex(4, 2).Int32(), x[2]; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestSliceSetMakeSlice(t *testing.T) {
	x := []int32{8, 9, 10}
	unsafevalue.ValueOf(&x).SliceSetMakeSlice(reflect.TypeOf(x).Elem(), 1, 2)
	if got, want := len(x), 1; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
	if got, want := cap(x), 2; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
	if got, want := x[0], int32(0); got != want {
		t.Errorf("got %v, want %v", got, want)
	}
	x = append(x, 1)
	if got, want := len(x), 2; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
	if got, want := cap(x), 2; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
	if got, want := x[1], int32(1); got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestArrayIndex(t *testing.T) {
	x := [3]int32{1, 2, 3}
	if got, want := unsafevalue.ValueOf(&x).ArrayIndex(4, 0).Int32(), x[0]; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
	if got, want := unsafevalue.ValueOf(&x).ArrayIndex(4, 1).Int32(), x[1]; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
	if got, want := unsafevalue.ValueOf(&x).ArrayIndex(4, 2).Int32(), x[2]; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestStructFieldOffset(t *testing.T) {
	type X struct {
		_ struct{}
		A int32
		B string
	}
	x := X{
		A: 3,
		B: "test",
	}
	v := unsafevalue.ValueOf(&x)
	offsetA := reflect.TypeOf(x).Field(1).Offset
	offsetB := reflect.TypeOf(x).Field(2).Offset
	if got, want := v.StructFieldOffset(offsetA).Int32(), x.A; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
	if got, want := v.StructFieldOffset(offsetB).String(), x.B; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestNilPointerIsNil(t *testing.T) {
	var x *int32
	if got, want := unsafevalue.ValueOf(&x).PointerIsNil(), true; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestNonNilPointerIsNil(t *testing.T) {
	var y int32
	x := &y
	if got, want := unsafevalue.ValueOf(&x).PointerIsNil(), false; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestPointerElem(t *testing.T) {
	var y int32 = 2
	x := &y
	if got, want := unsafevalue.ValueOf(&x).PointerElem().Int32(), y; got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestPointerSetNil(t *testing.T) {
	var y int32 = 2
	x := &y
	unsafevalue.ValueOf(&x).PointerSetNil()
	if got, want := x, (*int32)(nil); got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}

func TestPointerSetNew(t *testing.T) {
	var x *int32
	unsafevalue.ValueOf(&x).PointerSetNew(reflect.TypeOf(x).Elem())
	if got, want := *x, int32(0); got != want {
		t.Errorf("got %v, want %v", got, want)
	}
}
