/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Exception.java to edit this template
 */
package br.univali.cc.prog3.banco.exceptions;

/**
 *
 * @author eduar
 */
public class TransacaoContaInvalidaException extends Exception {

    /**
     * Creates a new instance of <code>TransacaoContaInvalidaException</code>
     * without detail message.
     */
    public TransacaoContaInvalidaException() {
    }

    /**
     * Constructs an instance of <code>TransacaoContaInvalidaException</code>
     * with the specified detail message.
     *
     * @param msg the detail message.
     */
    public TransacaoContaInvalidaException(String msg) {
        super(msg);
    }
}
