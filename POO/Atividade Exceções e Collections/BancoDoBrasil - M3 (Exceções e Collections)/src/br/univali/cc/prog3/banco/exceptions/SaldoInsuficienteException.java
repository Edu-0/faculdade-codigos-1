/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Exception.java to edit this template
 */
package br.univali.cc.prog3.banco.exceptions;

/**
 *
 * @author eduar
 */
public class SaldoInsuficienteException extends Exception {

    /**
     * Creates a new instance of <code>SaldoInsuficienteException</code> without
     * detail message.
     */
    public SaldoInsuficienteException() {
    }

    /**
     * Constructs an instance of <code>SaldoInsuficienteException</code> with
     * the specified detail message.
     *
     * @param msg the detail message.
     */
    public SaldoInsuficienteException(String msg) {
        super(msg);
    }
}
